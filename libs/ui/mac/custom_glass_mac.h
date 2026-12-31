// Fork-isolated pure native NSGlassEffectView tuning and crisp macOS glyph rasterization
// (libs/ui/mac/custom_glass_mac.h).
#pragma once
#import <Cocoa/Cocoa.h>
#import <CoreGraphics/CoreGraphics.h>
#include <stdbool.h>

// Pure native Liquid Glass mode: active when macOS 26+ NSGlassEffectView is dominant
// (>= 0.55) and the legacy behind-window UiFrostView blur is off.
// - Keeps shell_mac.m's root.layer continuous-corner mask intact so the borderless
//   window never exposes square corner artifacts.
// - Uses Aqua / DarkAqua on NSGlassEffectView (matching Apple's macOS 26/27 HIG) instead of
//   legacy NSVisualEffectView VibrantLight / VibrantDark appearance.
// - Ensures glass_view.frame tracks root.bounds exactly after programmatic resizes.
static inline void custom_apply_pure_native_glass(
    NSView *root,
    NSView *glass_view,
    bool glass_native,
    bool want_glass,
    bool want_frost,
    CGFloat gop,
    bool is_light
) {
    bool pure = glass_native && want_glass && !want_frost && gop >= 0.55;
    if (!pure) return;
    NSAppearanceName ap_name = is_light ? NSAppearanceNameAqua : NSAppearanceNameDarkAqua;
    NSAppearance *ap = [NSAppearance appearanceNamed:ap_name];
    if (glass_view && ![glass_view.appearance.name isEqualToString:ap_name]) {
        glass_view.appearance = ap;
    }
    if (root && glass_view && !NSEqualRects(glass_view.frame, root.bounds)) {
        glass_view.frame = root.bounds;
    }
}

// Snap glyphs to whole physical pixels on non-Retina 1x displays (scale < 1.5) so 1px CJK/Latin
// strokes don't smear across adjacent pixels; headless runs keep upstream subpixel bins.
static inline bool custom_glyph_snap_integer(bool headless, float scale) {
    return !headless && scale < 1.5f;
}

// Live macOS glyph rasterization: keep CoreGraphics font smoothing off on all scales (avoiding
// double-bolding with Metal's sRGB coverage transfer), while disabling fractional subpixel
// positioning on non-Retina 1x displays (scale < 1.5) so 1px strokes align cleanly to pixels.
static inline void custom_configure_glyph_ctx(CGContextRef ctx, bool headless, float scale) {
    bool non_retina_1x = custom_glyph_snap_integer(headless, scale);
    CGContextSetAllowsAntialiasing(ctx, true);
    CGContextSetShouldAntialias(ctx, true);
    CGContextSetAllowsFontSmoothing(ctx, false);
    CGContextSetShouldSmoothFonts(ctx, false);
    bool subpx = headless || !non_retina_1x;
    CGContextSetShouldSubpixelPositionFonts(ctx, subpx);
    CGContextSetAllowsFontSubpixelPositioning(ctx, subpx);
}

// On live 1x displays with fractional ui_scale (e.g. 1.15x), match FrameUniforms.viewport_pt to
// the actual rounded CAMetalLayer drawable dimensions so glyph_vs maps integer glyph pixels 1:1
// onto physical pixels without nearest-neighbor row/column drift.
static inline void custom_exact_pixel_viewport(
    bool headless,
    float scale,
    uint32_t width_pt,
    uint32_t height_pt,
    NSUInteger tex_w,
    NSUInteger tex_h,
    float *out_w,
    float *out_h
) {
    if (!headless && scale > 0.0f && scale < 1.5f && tex_w > 0 && tex_h > 0) {
        *out_w = (float)tex_w / scale;
        *out_h = (float)tex_h / scale;
    } else {
        *out_w = (float)width_pt;
        *out_h = (float)height_pt;
    }
}
