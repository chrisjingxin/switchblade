// Fork-isolated text fixes for live macOS windows (libs/ui/mac/custom_glyph_mac.h).
//
// 1. Compositing: over a transparent destination (pure native glass, no Metal plate) the window
//    server blends the layer in sRGB space, where upstream's linear-light coverage transfer
//    over-darkens glyph edges. A runtime-compiled copy of glyph_fs emits plain sRGB-space
//    coverage there. shaders.metal.inc stays untouched, so shaders.metallib needs no rebuild.
// 2. Weight: non-Retina 1x displays mix some CoreGraphics font smoothing into the glyph raster.
//
// Headless frames use neither, so pixel tests and screenshots keep upstream output.
#pragma once
#import <Cocoa/Cocoa.h>
#import <CoreText/CoreText.h>
#import <Metal/Metal.h>
#include "custom_glass_mac.h"

// 0 keeps the thin unsmoothed raster, 1 is the full (heavy) system dilation.
#define CUSTOM_SMOOTH_MIX_1X 0.3f

// `raster` holds the unsmoothed gw x gh coverage. On live 1x displays, redraws the glyph smoothed
// into `ctx` and moves `raster` CUSTOM_SMOOTH_MIX_1X of the way toward it.
static inline void custom_mix_smoothed_glyph(
    CGContextRef ctx,
    CTFontRef font,
    CGGlyph glyph,
    CGPoint pos,
    bool headless,
    float scale,
    CGFloat translate_y,
    uint8_t *raster,
    int gw,
    int gh
) {
    if (!custom_glyph_snap_integer(headless, scale)) return;
    uint8_t *scratch = (uint8_t *)CGBitmapContextGetData(ctx);
    size_t stride = CGBitmapContextGetBytesPerRow(ctx);
    for (int y = 0; y < gh; y++) memset(scratch + (size_t)y * stride, 0, (size_t)gw);
    CGContextSaveGState(ctx);
    custom_configure_glyph_ctx(ctx, headless, scale);
    CGContextSetAllowsFontSmoothing(ctx, true);
    CGContextSetShouldSmoothFonts(ctx, true);
    CGContextSetGrayFillColor(ctx, 1.0, 1.0);
    CGContextTranslateCTM(ctx, 0.0, translate_y);
    CGContextScaleCTM(ctx, scale, scale);
    CTFontDrawGlyphs(font, &glyph, &pos, 1, ctx);
    CGContextRestoreGState(ctx);
    for (int y = 0; y < gh; y++) {
        uint8_t *dst = raster + (size_t)y * (size_t)gw;
        const uint8_t *src = scratch + (size_t)y * stride;
        for (int x = 0; x < gw; x++) {
            dst[x] = (uint8_t)((float)dst[x] + CUSTOM_SMOOTH_MIX_1X * ((float)src[x] - (float)dst[x]) + 0.5f);
        }
    }
}

// Splice the transparent-destination blend into upstream's glyph_fs. Returns nil if any anchor
// moved, so an upstream shader change degrades to upstream text rather than a broken pipeline.
static inline NSString *custom_glyph_source(const char *msl, size_t len) {
    NSMutableString *src = [[NSMutableString alloc] initWithBytes:msl length:len encoding:NSUTF8StringEncoding];
    if (!src) return nil;
    NSRange fs = [src rangeOfString:@"fragment float4 glyph_fs("];
    if (fs.location == NSNotFound) return nil;
    NSRange tail = NSMakeRange(fs.location, src.length - fs.location);
    NSRange params = [src rangeOfString:@"[[buffer(2)]]\n) {" options:0 range:tail];
    NSRange ret = [src rangeOfString:@"return lin * boosted;" options:0 range:tail];
    if (params.location == NSNotFound || ret.location == NSNotFound || ret.location < params.location) return nil;
    // Edit back to front so earlier ranges stay valid.
    [src replaceCharactersInRange:ret withString:
        @"float4 upstream = lin * boosted;\n"
        @"    if (custom_dst.a >= 1.0f) return upstream;\n"
        @"    return mix(custom_clear_text(lin, cov * coverage_scale), upstream, custom_dst.a);"];
    [src replaceCharactersInRange:params withString:@"[[buffer(2)]],\n    float4 custom_dst [[color(0)]]\n) {"];
    [src insertString:
        @"static inline float4 custom_clear_text(float4 lin, float cov) {\n"
        @"    float3 ink = saturate(lin.rgb / max(lin.a, 1e-6f));\n"
        @"    float a = saturate(cov * lin.a);\n"
        @"    float3 s = float3(txb_srgb_encode(ink.r), txb_srgb_encode(ink.g), txb_srgb_encode(ink.b)) * a;\n"
        @"    return float4(txb_srgb_decode(s.r), txb_srgb_decode(s.g), txb_srgb_decode(s.b), a);\n"
        @"}\n\n" atIndex:fs.location];
    return src;
}

// Same attachment format and premultiplied source-over blend as upstream's PIPE_GLYPH.
static inline id<MTLRenderPipelineState> custom_build_glyph_state(id<MTLDevice> device, const char *msl, size_t len) {
    NSString *src = custom_glyph_source(msl, len);
    if (!src) {
        fprintf(stderr, "ui metal: custom glyph anchors not found; using upstream glyph_fs\n");
        return nil;
    }
    MTLCompileOptions *opts = [[MTLCompileOptions alloc] init];
    opts.mathMode = MTLMathModeSafe;
    NSError *err = nil;
    id<MTLLibrary> lib = [device newLibraryWithSource:src options:opts error:&err];
    MTLRenderPipelineDescriptor *pd = [MTLRenderPipelineDescriptor new];
    pd.vertexFunction = [lib newFunctionWithName:@"glyph_vs"];
    pd.fragmentFunction = [lib newFunctionWithName:@"glyph_fs"];
    MTLRenderPipelineColorAttachmentDescriptor *color = pd.colorAttachments[0];
    color.pixelFormat = MTLPixelFormatBGRA8Unorm_sRGB;
    color.blendingEnabled = YES;
    color.sourceRGBBlendFactor = MTLBlendFactorOne;
    color.sourceAlphaBlendFactor = MTLBlendFactorOne;
    color.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    color.destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    id<MTLRenderPipelineState> state = lib ? [device newRenderPipelineStateWithDescriptor:pd error:&err] : nil;
    if (!state) fprintf(stderr, "ui metal: custom glyph pipeline failed: %s\n", err.localizedDescription.UTF8String);
    return state;
}

// The glyph pipeline to draw with: upstream's for headless frames, the spliced one for live ones.
// Built once per process; live frames are encoded for one device.
static inline id<MTLRenderPipelineState> custom_glyph_state(
    id<MTLRenderPipelineState> upstream,
    id<MTLDevice> device,
    bool headless,
    const char *msl,
    size_t len
) {
    if (headless) return upstream;
    static id<MTLRenderPipelineState> state;
    static dispatch_once_t once;
    dispatch_once(&once, ^{ state = custom_build_glyph_state(device, msl, len); });
    return state && state.device == device ? state : upstream;
}
