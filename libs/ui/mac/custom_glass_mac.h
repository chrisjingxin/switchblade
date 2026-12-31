// Fork-isolated pure native NSGlassEffectView tuning and crisp macOS glyph rasterization
// (libs/ui/mac/custom_glass_mac.h).
#pragma once
#import <Cocoa/Cocoa.h>
#import <CoreGraphics/CoreGraphics.h>
#import <QuartzCore/QuartzCore.h>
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

// System frost: frost with no native glass, marked by a Clear style (see custom_glass_style_mac.h).
// Uses AppKit's Popover material with a softer color boost; every other frost stays on upstream's
// tuned HUD material.
static inline void custom_apply_system_frost(NSVisualEffectView *frost, bool want_frost, bool want_glass, bool clear_style) {
    bool system = want_frost && !want_glass && clear_style;
    NSVisualEffectMaterial material = system ? NSVisualEffectMaterialPopover : NSVisualEffectMaterialHUDWindow;
    if (frost && frost.material != material) frost.material = material;
}

// Popover boosts color behind it 2x, which turns a saturated window into a hard band.
static inline void custom_tune_system_frost(NSVisualEffectMaterial material, CALayer *backdrop) {
    if (material != NSVisualEffectMaterialPopover) return;
    @try {
        for (id filter in backdrop.filters) {
            if (![[filter valueForKey:@"name"] isEqual:@"colorSaturate"]) continue;
            [backdrop setValue:@1.4 forKeyPath:@"filters.colorSaturate.inputAmount"];
            break;
        }
    } @catch (NSException *e) {
        (void)e;
    }
}

// Snap glyphs to whole physical pixels on non-Retina 1x displays (scale < 1.5) so 1px CJK/Latin
// strokes don't smear across adjacent pixels; headless runs keep upstream subpixel bins.
static inline bool custom_glyph_snap_integer(bool headless, float scale) {
    return !headless && scale < 1.5f;
}

// Live macOS glyph rasterization: base raster with CoreGraphics font smoothing off (1x displays
// then mix some back in, see custom_glyph_mac.h), while disabling fractional subpixel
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
    // The atlas keys its own quarter-pixel bins, so CoreGraphics must not quantize them again.
    CGContextSetAllowsFontSubpixelQuantization(ctx, false);
    CGContextSetShouldSubpixelQuantizeFonts(ctx, false);
}
