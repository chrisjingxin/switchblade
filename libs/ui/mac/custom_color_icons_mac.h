#ifndef CUSTOM_COLOR_ICONS_MAC_H
#define CUSTOM_COLOR_ICONS_MAC_H

#ifdef __APPLE__
#include <CoreGraphics/CoreGraphics.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    CGFloat r, g, b;
    bool dark;
    CGFloat sun_r, sun_g, sun_b;
    CGFloat red_r, red_g, red_b;
    CGFloat blue_r, blue_g, blue_b;
    CGFloat green_r, green_g, green_b;
    CGFloat teal_r, teal_g, teal_b;
    CGFloat iris_r, iris_g, iris_b;
    CGFloat cloud_r, cloud_g, cloud_b;
} SbPalette;

static inline SbPalette sb_make_palette(uint32_t rgb24) {
    CGFloat r = (CGFloat)((rgb24 >> 16) & 0xffu) / 255.0;
    CGFloat g = (CGFloat)((rgb24 >> 8) & 0xffu) / 255.0;
    CGFloat b = (CGFloat)(rgb24 & 0xffu) / 255.0;
    CGFloat lum = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    bool dark = lum >= (135.0 / 255.0);
    SbPalette p;
    p.r = r; p.g = g; p.b = b; p.dark = dark;
    if (dark) {
        p.sun_r = 1.00; p.sun_g = 0.75; p.sun_b = 0.22;
        p.red_r = 1.00; p.red_g = 0.36; p.red_b = 0.42;
        p.blue_r = 0.36; p.blue_g = 0.68; p.blue_b = 1.00;
        p.green_r = 0.32; p.green_g = 0.85; p.green_b = 0.56;
        p.teal_r = 0.30; p.teal_g = 0.82; p.teal_b = 0.86;
        p.iris_r = 0.66; p.iris_g = 0.56; p.iris_b = 1.00;
        p.cloud_r = 0.94; p.cloud_g = 0.96; p.cloud_b = 0.99;
    } else {
        p.sun_r = 0.94; p.sun_g = 0.58; p.sun_b = 0.06;
        p.red_r = 0.86; p.red_g = 0.19; p.red_b = 0.27;
        p.blue_r = 0.10; p.blue_g = 0.44; p.blue_b = 0.88;
        p.green_r = 0.09; p.green_g = 0.56; p.green_b = 0.35;
        p.teal_r = 0.06; p.teal_g = 0.50; p.teal_b = 0.58;
        p.iris_r = 0.40; p.iris_g = 0.27; p.iris_b = 0.82;
        p.cloud_r = 0.46; p.cloud_g = 0.52; p.cloud_b = 0.62;
    }
    return p;
}

static inline void sb_fill_rrect(CGContextRef ctx, CGFloat x, CGFloat y, CGFloat w, CGFloat h, CGFloat rad,
                                 CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGPathRef path = CGPathCreateWithRoundedRect(CGRectMake(x, y, w, h), rad, rad, NULL);
    CGContextSetRGBFillColor(ctx, r, g, b, a);
    CGContextAddPath(ctx, path);
    CGContextFillPath(ctx);
    CGPathRelease(path);
}

static inline void sb_stroke_rrect(CGContextRef ctx, CGFloat x, CGFloat y, CGFloat w, CGFloat h, CGFloat rad,
                                   CGFloat lw, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGPathRef path = CGPathCreateWithRoundedRect(CGRectMake(x, y, w, h), rad, rad, NULL);
    CGContextSetLineWidth(ctx, lw);
    CGContextSetRGBStrokeColor(ctx, r, g, b, a);
    CGContextAddPath(ctx, path);
    CGContextStrokePath(ctx);
    CGPathRelease(path);
}

static inline void sb_fill_circle(CGContextRef ctx, CGFloat cx, CGFloat cy, CGFloat rad,
                                  CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGContextSetRGBFillColor(ctx, r, g, b, a);
    CGContextFillEllipseInRect(ctx, CGRectMake(cx - rad, cy - rad, rad * 2.0, rad * 2.0));
}

static inline void sb_stroke_circle(CGContextRef ctx, CGFloat cx, CGFloat cy, CGFloat rad,
                                    CGFloat lw, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGContextSetLineWidth(ctx, lw);
    CGContextSetRGBStrokeColor(ctx, r, g, b, a);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(cx - rad, cy - rad, rad * 2.0, rad * 2.0));
}

static inline void sb_line(CGContextRef ctx, CGFloat x1, CGFloat y1, CGFloat x2, CGFloat y2,
                           CGFloat lw, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGContextSetLineWidth(ctx, lw);
    CGContextSetRGBStrokeColor(ctx, r, g, b, a);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, x1, y1);
    CGContextAddLineToPoint(ctx, x2, y2);
    CGContextStrokePath(ctx);
}

static inline bool sb_eq(const char *a, const char *b) { return strcmp(a, b) == 0; }

// 1. Weather (golden-orange sun + crisp multi-lobe cloud)
static inline void sb_mc_weather(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 10.2, 5.8, 3.3, p.sun_r, p.sun_g, p.sun_b, 1.0);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 4.1, 12.6);
    CGContextAddLineToPoint(ctx, 10.6, 12.6);
    CGContextAddArc(ctx, 10.6, 10.2, 2.4, (CGFloat)M_PI_2, -(CGFloat)M_PI_2, 1);
    CGContextAddCurveToPoint(ctx, 10.2, 5.5, 5.8, 5.4, 5.0, 7.9);
    CGContextAddArc(ctx, 4.1, 10.25, 2.35, -(CGFloat)M_PI_2, (CGFloat)M_PI_2, 1);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.cloud_r, p.cloud_g, p.cloud_b, p.dark ? 0.96 : 0.92);
    CGContextFillPath(ctx);
    sb_fill_rrect(ctx, 3.6, 10.2, 7.4, 1.6, 0.8, 1.0, 1.0, 1.0, p.dark ? 0.30 : 0.22);
}

// 2. Calendar / Schedule (translucent body + crimson header + twin rings + date grid)
static inline void sb_mc_calendar(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.1, 3.1, 11.8, 10.8, 2.3, p.r, p.g, p.b, 0.28);
    sb_stroke_rrect(ctx, 2.1, 3.1, 11.8, 10.8, 2.3, 0.55, p.r, p.g, p.b, 0.42);
    sb_fill_rrect(ctx, 2.1, 3.1, 11.8, 3.6, 1.8, p.red_r, p.red_g, p.red_b, 0.96);
    sb_fill_rrect(ctx, 2.1, 5.1, 11.8, 1.6, 0.0, p.red_r, p.red_g, p.red_b, 0.96);
    sb_fill_rrect(ctx, 4.7, 1.7, 1.3, 2.7, 0.65, p.r, p.g, p.b, 0.96);
    sb_fill_rrect(ctx, 10.0, 1.7, 1.3, 2.7, 0.65, p.r, p.g, p.b, 0.96);
    for (int col = 0; col < 3; col++) {
        CGFloat cx = 4.9 + (CGFloat)col * 3.1;
        sb_fill_circle(ctx, cx, 8.9, 0.88, p.r, p.g, p.b, 0.90);
        sb_fill_circle(ctx, cx, 11.6, 0.88, col == 1 ? p.red_r : p.r, col == 1 ? p.red_g : p.g, col == 1 ? p.red_b : p.b, col == 1 ? 0.96 : 0.68);
    }
}

// 3. Calculator (sapphire body + display + golden-orange operator & wide '=' buttons)
static inline void sb_mc_calculator(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.8, 1.6, 10.4, 12.8, 2.2, p.blue_r, p.blue_g, p.blue_b, 0.28);
    sb_stroke_rrect(ctx, 2.8, 1.6, 10.4, 12.8, 2.2, 0.55, p.blue_r, p.blue_g, p.blue_b, 0.45);
    sb_fill_rrect(ctx, 4.4, 3.2, 7.2, 2.9, 0.85, p.blue_r, p.blue_g, p.blue_b, 0.95);
    sb_fill_circle(ctx, 5.4, 8.2, 0.95, p.blue_r, p.blue_g, p.blue_b, 0.92);
    sb_fill_circle(ctx, 8.0, 8.2, 0.95, p.blue_r, p.blue_g, p.blue_b, 0.92);
    sb_fill_circle(ctx, 10.6, 8.2, 1.0, p.sun_r, p.sun_g, p.sun_b, 1.0);
    sb_fill_circle(ctx, 5.4, 11.3, 0.95, p.blue_r, p.blue_g, p.blue_b, 0.78);
    sb_fill_rrect(ctx, 7.05, 10.3, 4.55, 2.0, 1.0, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

// 4. Color Picker (glass barrel + rose grip + vivid red tip + amber swatch)
static inline void sb_mc_color_picker(CGContextRef ctx, SbPalette p) {
    CGContextSaveGState(ctx);
    CGContextTranslateCTM(ctx, 8.0, 8.0);
    CGContextRotateCTM(ctx, -(CGFloat)M_PI_4);
    sb_fill_rrect(ctx, -4.8, -1.65, 6.8, 3.3, 1.1, p.r, p.g, p.b, 0.34);
    sb_stroke_rrect(ctx, -4.8, -1.65, 6.8, 3.3, 1.1, 0.55, p.r, p.g, p.b, 0.65);
    sb_fill_rrect(ctx, 1.2, -1.9, 4.0, 3.8, 1.7, p.r, p.g, p.b, 0.96);
    sb_fill_rrect(ctx, -4.4, -1.1, 2.6, 2.2, 0.6, p.red_r, p.red_g, p.red_b, 0.96);
    CGContextRestoreGState(ctx);
    sb_fill_circle(ctx, 3.2, 12.6, 1.35, p.red_r, p.red_g, p.red_b, 1.0);
    sb_fill_circle(ctx, 12.1, 11.8, 1.65, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

// 5. Clipboard / Paste Deck (translucent iris board + solid top clip + layered lines + amber check dot)
static inline void sb_mc_clipboard(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.8, 3.0, 10.4, 11.4, 2.2, p.r, p.g, p.b, 0.28);
    sb_stroke_rrect(ctx, 2.8, 3.0, 10.4, 11.4, 2.2, 0.55, p.r, p.g, p.b, 0.44);
    sb_fill_rrect(ctx, 5.2, 1.7, 5.6, 2.5, 1.25, p.r, p.g, p.b, 0.98);
    sb_fill_circle(ctx, 5.4, 7.0, 0.95, p.green_r, p.green_g, p.green_b, 1.0);
    sb_fill_rrect(ctx, 7.2, 6.4, 4.1, 1.25, 0.62, p.r, p.g, p.b, 0.96);
    sb_fill_rrect(ctx, 4.7, 9.1, 6.6, 1.2, 0.6, p.r, p.g, p.b, 0.76);
    sb_fill_rrect(ctx, 4.7, 11.5, 4.5, 1.2, 0.6, p.r, p.g, p.b, 0.54);
}

// 6. Window Layout / Split (translucent teal frame + titlebar + solid active pane + dots)
static inline void sb_mc_window(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 1.8, 2.6, 12.4, 10.8, 2.2, p.teal_r, p.teal_g, p.teal_b, 0.28);
    sb_stroke_rrect(ctx, 1.8, 2.6, 12.4, 10.8, 2.2, 0.55, p.teal_r, p.teal_g, p.teal_b, 0.46);
    sb_fill_rrect(ctx, 1.8, 2.6, 12.4, 3.0, 1.7, p.teal_r, p.teal_g, p.teal_b, 0.58);
    sb_fill_rrect(ctx, 1.8, 4.2, 12.4, 1.4, 0.0, p.teal_r, p.teal_g, p.teal_b, 0.58);
    sb_fill_circle(ctx, 3.6, 4.1, 0.55, p.red_r, p.red_g, p.red_b, 0.95);
    sb_fill_circle(ctx, 5.2, 4.1, 0.55, p.sun_r, p.sun_g, p.sun_b, 0.95);
    sb_fill_circle(ctx, 6.8, 4.1, 0.55, p.green_r, p.green_g, p.green_b, 0.95);
    sb_fill_rrect(ctx, 3.1, 6.8, 4.5, 5.4, 1.1, p.teal_r, p.teal_g, p.teal_b, 0.98);
    sb_fill_rrect(ctx, 8.6, 6.8, 4.3, 2.3, 0.9, p.teal_r, p.teal_g, p.teal_b, 0.48);
    sb_fill_rrect(ctx, 8.6, 9.9, 4.3, 2.3, 0.9, p.teal_r, p.teal_g, p.teal_b, 0.34);
}

// 7. Trash (translucent rose bin + solid lid + ribs)
static inline void sb_mc_trash(CGContextRef ctx, SbPalette p) {
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 3.7, 5.1);
    CGContextAddLineToPoint(ctx, 12.3, 5.1);
    CGContextAddLineToPoint(ctx, 11.6, 12.9);
    CGContextAddQuadCurveToPoint(ctx, 11.5, 14.2, 10.2, 14.2);
    CGContextAddLineToPoint(ctx, 5.8, 14.2);
    CGContextAddQuadCurveToPoint(ctx, 4.5, 14.2, 4.4, 12.9);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.red_r, p.red_g, p.red_b, 0.34);
    CGContextFillPath(ctx);
    sb_fill_rrect(ctx, 2.5, 3.6, 11.0, 1.5, 0.75, p.red_r, p.red_g, p.red_b, 0.98);
    sb_fill_rrect(ctx, 5.8, 1.9, 4.4, 1.6, 0.8, p.red_r, p.red_g, p.red_b, 0.96);
    sb_line(ctx, 6.5, 7.1, 6.5, 12.0, 1.25, p.red_r, p.red_g, p.red_b, 0.95);
    sb_line(ctx, 9.5, 7.1, 9.5, 12.0, 1.25, p.red_r, p.red_g, p.red_b, 0.95);
}

// 8. Timer / Clock (amber dial + crown + coral second hand)
static inline void sb_mc_timer(CGContextRef ctx, SbPalette p, bool is_clock) {
    CGFloat cy = is_clock ? 8.2 : 9.0;
    CGFloat rad = is_clock ? 5.6 : 5.1;
    sb_fill_circle(ctx, 8.0, cy, rad, p.sun_r, p.sun_g, p.sun_b, 0.28);
    sb_stroke_circle(ctx, 8.0, cy, rad, 1.0, p.sun_r, p.sun_g, p.sun_b, 0.82);
    if (!is_clock) {
        sb_fill_rrect(ctx, 5.9, 1.7, 4.2, 1.4, 0.7, p.sun_r, p.sun_g, p.sun_b, 0.98);
        sb_line(ctx, 11.8, 3.9, 13.0, 5.1, 1.25, p.sun_r, p.sun_g, p.sun_b, 0.92);
    }
    sb_line(ctx, 8.0, cy, 8.0, cy - 3.0, 1.45, p.r, p.g, p.b, 0.98);
    sb_line(ctx, 8.0, cy, 10.4, cy + 1.4, 1.25, p.red_r, p.red_g, p.red_b, 0.96);
    sb_fill_circle(ctx, 8.0, cy, 0.9, p.red_r, p.red_g, p.red_b, 1.0);
}

// 9. Paintpalette / Accent (translucent disc + 4 vivid paint dots)
static inline void sb_mc_palette(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 5.9, p.r, p.g, p.b, 0.24);
    sb_stroke_circle(ctx, 8.0, 8.0, 5.9, 0.9, p.r, p.g, p.b, 0.65);
    sb_fill_circle(ctx, 5.6, 5.9, 1.45, p.blue_r, p.blue_g, p.blue_b, 1.0);
    sb_fill_circle(ctx, 9.7, 5.2, 1.35, p.sun_r, p.sun_g, p.sun_b, 1.0);
    sb_fill_circle(ctx, 10.8, 8.9, 1.35, p.green_r, p.green_g, p.green_b, 1.0);
    sb_fill_circle(ctx, 6.2, 10.3, 1.45, p.red_r, p.red_g, p.red_b, 1.0);
}

// 10. Globe / Language (sapphire ocean + crisp meridians + teal/emerald land hints)
static inline void sb_mc_globe(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 5.8, p.blue_r, p.blue_g, p.blue_b, 0.28);
    sb_fill_rrect(ctx, 4.4, 4.9, 3.0, 2.1, 1.0, p.green_r, p.green_g, p.green_b, 0.70);
    sb_fill_rrect(ctx, 8.6, 8.6, 3.2, 2.3, 1.0, p.teal_r, p.teal_g, p.teal_b, 0.72);
    sb_stroke_circle(ctx, 8.0, 8.0, 5.8, 1.15, p.blue_r, p.blue_g, p.blue_b, 0.95);
    CGContextSetLineWidth(ctx, 0.95);
    CGContextSetRGBStrokeColor(ctx, p.blue_r, p.blue_g, p.blue_b, 0.85);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(5.5, 2.2, 5.0, 11.6));
    sb_line(ctx, 2.4, 8.0, 13.6, 8.0, 0.95, p.blue_r, p.blue_g, p.blue_b, 0.85);
}

// 11. Widgets (4 layered bento tiles: solid teal + translucent teal + warm amber accent)
static inline void sb_mc_widgets(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.0, 2.0, 5.4, 5.4, 1.5, p.teal_r, p.teal_g, p.teal_b, 0.98);
    sb_fill_rrect(ctx, 8.6, 2.0, 5.4, 5.4, 1.5, p.blue_r, p.blue_g, p.blue_b, 0.48);
    sb_fill_rrect(ctx, 2.0, 8.6, 5.4, 5.4, 1.5, p.teal_r, p.teal_g, p.teal_b, 0.36);
    sb_fill_rrect(ctx, 8.6, 8.6, 5.4, 5.4, 1.5, p.sun_r, p.sun_g, p.sun_b, 0.96);
}

// 12. Sun / Appearance (golden core + radial rays)
static inline void sb_mc_sun(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 3.6, p.sun_r, p.sun_g, p.sun_b, 1.0);
    for (int i = 0; i < 8; i++) {
        CGFloat ang = (CGFloat)i * (CGFloat)M_PI_4;
        sb_line(ctx, 8.0 + cos(ang) * 4.9, 8.0 + sin(ang) * 4.9,
                8.0 + cos(ang) * 6.5, 8.0 + sin(ang) * 6.5,
                1.25, p.sun_r, p.sun_g, p.sun_b, 0.92);
    }
}

// 12b. Dark Mode / Appearance half (amber sun + iris crescent moon)
static inline void sb_mc_dark_mode(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 5.8, p.iris_r, p.iris_g, p.iris_b, 0.24);
    CGContextSaveGState(ctx);
    CGContextClipToRect(ctx, CGRectMake(0.0, 0.0, 8.0, 16.0));
    sb_fill_circle(ctx, 8.0, 8.0, 5.4, p.sun_r, p.sun_g, p.sun_b, 0.96);
    CGContextRestoreGState(ctx);
    CGContextSaveGState(ctx);
    CGContextClipToRect(ctx, CGRectMake(8.0, 0.0, 8.0, 16.0));
    sb_fill_circle(ctx, 8.0, 8.0, 5.4, p.iris_r, p.iris_g, p.iris_b, 0.94);
    CGContextRestoreGState(ctx);
    sb_stroke_circle(ctx, 8.0, 8.0, 5.8, 1.0, p.r, p.g, p.b, 0.65);
}

// 13. AI / Chat / Feedback (dual layered bubbles + glowing dots)
static inline void sb_mc_chat(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 6.2, 2.6, 7.6, 6.0, 2.2, p.blue_r, p.blue_g, p.blue_b, 0.42);
    sb_fill_rrect(ctx, 2.2, 5.6, 9.2, 6.8, 2.5, p.iris_r, p.iris_g, p.iris_b, 0.96);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 3.8, 11.4);
    CGContextAddLineToPoint(ctx, 3.2, 14.0);
    CGContextAddLineToPoint(ctx, 6.4, 12.1);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.iris_r, p.iris_g, p.iris_b, 0.96);
    CGContextFillPath(ctx);
    sb_fill_circle(ctx, 4.7, 9.0, 0.85, p.sun_r, p.sun_g, p.sun_b, 1.0);
    sb_fill_circle(ctx, 6.8, 9.0, 0.85, 1.0, 1.0, 1.0, 0.95);
    sb_fill_circle(ctx, 8.9, 9.0, 0.85, p.teal_r, p.teal_g, p.teal_b, 1.0);
}

// 14. Shield / Lock / Secrets (emerald translucent shield + bright check or gold keyhole)
static inline void sb_mc_shield(CGContextRef ctx, SbPalette p, bool lock_mode) {
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 8.0, 1.7);
    CGContextAddLineToPoint(ctx, 13.4, 3.7);
    CGContextAddLineToPoint(ctx, 13.4, 7.9);
    CGContextAddCurveToPoint(ctx, 13.4, 11.2, 11.0, 13.3, 8.0, 14.5);
    CGContextAddCurveToPoint(ctx, 5.0, 13.3, 2.6, 11.2, 2.6, 7.9);
    CGContextAddLineToPoint(ctx, 2.6, 3.7);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.green_r, p.green_g, p.green_b, 0.30);
    CGContextFillPath(ctx);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 8.0, 1.7);
    CGContextAddLineToPoint(ctx, 13.4, 3.7);
    CGContextAddLineToPoint(ctx, 13.4, 7.9);
    CGContextAddCurveToPoint(ctx, 13.4, 11.2, 11.0, 13.3, 8.0, 14.5);
    CGContextAddCurveToPoint(ctx, 5.0, 13.3, 2.6, 11.2, 2.6, 7.9);
    CGContextAddLineToPoint(ctx, 2.6, 3.7);
    CGContextClosePath(ctx);
    CGContextSetLineWidth(ctx, 1.15);
    CGContextSetRGBStrokeColor(ctx, p.green_r, p.green_g, p.green_b, 0.94);
    CGContextStrokePath(ctx);
    if (lock_mode) {
        sb_fill_rrect(ctx, 5.6, 7.1, 4.8, 4.0, 1.0, p.green_r, p.green_g, p.green_b, 0.96);
        CGContextSetLineWidth(ctx, 1.2);
        CGContextSetRGBStrokeColor(ctx, p.green_r, p.green_g, p.green_b, 0.96);
        CGContextBeginPath(ctx);
        CGContextAddArc(ctx, 8.0, 6.8, 1.5, (CGFloat)M_PI, 0.0, 0);
        CGContextStrokePath(ctx);
        sb_fill_circle(ctx, 8.0, 9.1, 0.72, p.sun_r, p.sun_g, p.sun_b, 1.0);
    } else {
        CGContextSetLineWidth(ctx, 1.55);
        CGContextSetRGBStrokeColor(ctx, p.green_r, p.green_g, p.green_b, 1.0);
        CGContextBeginPath(ctx);
        CGContextMoveToPoint(ctx, 5.5, 8.1);
        CGContextAddLineToPoint(ctx, 7.3, 9.9);
        CGContextAddLineToPoint(ctx, 10.7, 6.3);
        CGContextStrokePath(ctx);
    }
}

// 15. Bell / Meeting Notifications (amber-rose bell + vivid red badge dot)
static inline void sb_mc_bell(CGContextRef ctx, SbPalette p) {
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 3.2, 11.4);
    CGContextAddLineToPoint(ctx, 4.2, 9.6);
    CGContextAddLineToPoint(ctx, 4.2, 6.8);
    CGContextAddArc(ctx, 8.0, 6.8, 3.8, (CGFloat)M_PI, 0.0, 0);
    CGContextAddLineToPoint(ctx, 11.8, 9.6);
    CGContextAddLineToPoint(ctx, 12.8, 11.4);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.sun_r, p.sun_g, p.sun_b, 0.42);
    CGContextFillPath(ctx);
    sb_fill_rrect(ctx, 2.7, 10.7, 10.6, 1.35, 0.67, p.r, p.g, p.b, 0.94);
    sb_fill_circle(ctx, 8.0, 12.8, 1.3, p.r, p.g, p.b, 0.92);
    sb_fill_circle(ctx, 11.9, 4.0, 2.15, p.red_r, p.red_g, p.red_b, 1.0);
}

// 16. Audio / Music
static inline void sb_mc_music(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 5.8, 2.2, 7.2, 2.3, 0.8, p.iris_r, p.iris_g, p.iris_b, 0.55);
    sb_line(ctx, 6.4, 11.4, 6.4, 3.7, 1.4, p.red_r, p.red_g, p.red_b, 0.96);
    sb_line(ctx, 12.5, 9.9, 12.5, 2.4, 1.4, p.red_r, p.red_g, p.red_b, 0.96);
    sb_line(ctx, 6.4, 3.9, 12.5, 2.5, 1.7, p.red_r, p.red_g, p.red_b, 0.98);
    sb_fill_circle(ctx, 4.8, 11.6, 2.0, p.red_r, p.red_g, p.red_b, 1.0);
    sb_fill_circle(ctx, 10.9, 10.1, 2.0, p.red_r, p.red_g, p.red_b, 1.0);
}

static inline void sb_mc_speaker(CGContextRef ctx, SbPalette p) {
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 2.4, 6.0);
    CGContextAddLineToPoint(ctx, 5.2, 6.0);
    CGContextAddLineToPoint(ctx, 8.6, 3.2);
    CGContextAddLineToPoint(ctx, 8.6, 12.8);
    CGContextAddLineToPoint(ctx, 5.2, 10.0);
    CGContextAddLineToPoint(ctx, 2.4, 10.0);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.r, p.g, p.b, 0.92);
    CGContextFillPath(ctx);
    CGContextSetLineWidth(ctx, 1.25);
    CGContextSetRGBStrokeColor(ctx, p.blue_r, p.blue_g, p.blue_b, 0.88);
    CGContextBeginPath(ctx);
    CGContextAddArc(ctx, 8.8, 8.0, 2.4, -0.75, 0.75, 0);
    CGContextStrokePath(ctx);
    CGContextSetRGBStrokeColor(ctx, p.r, p.g, p.b, 0.56);
    CGContextBeginPath(ctx);
    CGContextAddArc(ctx, 8.8, 8.0, 4.4, -0.75, 0.75, 0);
    CGContextStrokePath(ctx);
}

// 17. Folder / Doc / Snippets
static inline void sb_mc_folder(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 1.8, 3.2, 5.6, 3.0, 1.1, p.r, p.g, p.b, 0.92);
    sb_fill_rrect(ctx, 1.8, 4.8, 12.4, 8.6, 1.9, p.r, p.g, p.b, 0.34);
    sb_stroke_rrect(ctx, 1.8, 4.8, 12.4, 8.6, 1.9, 0.6, p.r, p.g, p.b, 0.65);
    sb_fill_rrect(ctx, 2.4, 6.2, 11.2, 1.2, 0.6, p.sun_r, p.sun_g, p.sun_b, 0.45);
}

static inline void sb_mc_doc(CGContextRef ctx, SbPalette p, bool snippet) {
    sb_fill_rrect(ctx, 3.0, 1.8, 10.0, 12.4, 1.8, p.r, p.g, p.b, 0.28);
    sb_stroke_rrect(ctx, 3.0, 1.8, 10.0, 12.4, 1.8, 0.6, p.r, p.g, p.b, 0.52);
    if (snippet) {
        sb_fill_rrect(ctx, 4.8, 4.0, 2.6, 2.6, 0.7, p.sun_r, p.sun_g, p.sun_b, 0.95);
        sb_fill_rrect(ctx, 8.4, 4.7, 2.8, 1.2, 0.6, p.r, p.g, p.b, 0.92);
    } else {
        sb_fill_rrect(ctx, 4.9, 4.2, 4.2, 1.25, 0.6, p.r, p.g, p.b, 0.96);
    }
    sb_fill_rrect(ctx, 4.9, 7.8, 6.2, 1.15, 0.57, p.r, p.g, p.b, 0.72);
    sb_fill_rrect(ctx, 4.9, 10.6, 4.6, 1.15, 0.57, p.r, p.g, p.b, 0.50);
}

// 18. Settings Gear & Glass Knobs Sliders
static inline void sb_mc_gear(CGContextRef ctx, SbPalette p) {
    for (int i = 0; i < 8; i++) {
        CGFloat ang = (CGFloat)i * (CGFloat)M_PI_4;
        CGContextSaveGState(ctx);
        CGContextTranslateCTM(ctx, 8.0, 8.0);
        CGContextRotateCTM(ctx, ang);
        sb_fill_rrect(ctx, -1.35, -6.2, 2.7, 3.0, 0.75, p.blue_r, p.blue_g, p.blue_b, 0.88);
        CGContextRestoreGState(ctx);
    }
    sb_fill_circle(ctx, 8.0, 8.0, 4.6, p.blue_r, p.blue_g, p.blue_b, 0.42);
    sb_stroke_circle(ctx, 8.0, 8.0, 4.6, 1.1, p.blue_r, p.blue_g, p.blue_b, 0.95);
    sb_fill_circle(ctx, 8.0, 8.0, 2.1, p.teal_r, p.teal_g, p.teal_b, 0.98);
}

static inline void sb_mc_sliders(CGContextRef ctx, SbPalette p) {
    sb_line(ctx, 2.4, 4.1, 13.6, 4.1, 1.2, p.r, p.g, p.b, 0.36);
    sb_fill_circle(ctx, 5.5, 4.1, 1.6, p.blue_r, p.blue_g, p.blue_b, 1.0);
    sb_line(ctx, 2.4, 8.0, 13.6, 8.0, 1.2, p.r, p.g, p.b, 0.36);
    sb_fill_circle(ctx, 10.6, 8.0, 1.6, p.teal_r, p.teal_g, p.teal_b, 1.0);
    sb_line(ctx, 2.4, 11.9, 13.6, 11.9, 1.2, p.r, p.g, p.b, 0.36);
    sb_fill_circle(ctx, 6.8, 11.9, 1.6, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

// 19. Emoji Face (golden face + rosy cheeks + crisp smile)
static inline void sb_mc_emoji(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 5.9, p.sun_r, p.sun_g, p.sun_b, 0.34);
    sb_stroke_circle(ctx, 8.0, 8.0, 5.9, 1.05, p.sun_r, p.sun_g, p.sun_b, 0.95);
    sb_fill_circle(ctx, 4.8, 9.0, 1.15, p.red_r, p.red_g, p.red_b, 0.55);
    sb_fill_circle(ctx, 11.2, 9.0, 1.15, p.red_r, p.red_g, p.red_b, 0.55);
    sb_fill_circle(ctx, 6.0, 6.6, 0.85, p.r, p.g, p.b, 0.98);
    sb_fill_circle(ctx, 10.0, 6.6, 0.85, p.r, p.g, p.b, 0.98);
    CGContextSetLineWidth(ctx, 1.15);
    CGContextSetRGBStrokeColor(ctx, p.r, p.g, p.b, 0.98);
    CGContextBeginPath(ctx);
    CGContextAddArc(ctx, 8.0, 8.2, 2.8, 0.35, (CGFloat)M_PI - 0.35, 0);
    CGContextStrokePath(ctx);
}

// 20. Currency & Charts
static inline void sb_mc_chart(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.4, 8.6, 2.8, 5.0, 1.0, p.green_r, p.green_g, p.green_b, 0.38);
    sb_fill_rrect(ctx, 6.6, 5.8, 2.8, 7.8, 1.0, p.green_r, p.green_g, p.green_b, 0.68);
    sb_fill_rrect(ctx, 10.8, 2.9, 2.8, 10.7, 1.0, p.green_r, p.green_g, p.green_b, 0.98);
    sb_fill_circle(ctx, 12.2, 2.2, 1.05, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

static inline void sb_mc_currency(CGContextRef ctx, SbPalette p) {
    sb_fill_circle(ctx, 8.0, 8.0, 5.8, p.green_r, p.green_g, p.green_b, 0.28);
    sb_stroke_circle(ctx, 8.0, 8.0, 5.8, 1.1, p.green_r, p.green_g, p.green_b, 0.92);
    sb_line(ctx, 8.0, 3.9, 8.0, 12.1, 1.15, p.sun_r, p.sun_g, p.sun_b, 0.95);
    CGContextSetLineWidth(ctx, 1.25);
    CGContextSetRGBStrokeColor(ctx, p.green_r, p.green_g, p.green_b, 1.0);
    CGContextBeginPath(ctx);
    CGContextAddArc(ctx, 8.0, 6.4, 1.65, -0.2, (CGFloat)M_PI, 1);
    CGContextAddArc(ctx, 8.0, 9.6, 1.65, -(CGFloat)M_PI_2, (CGFloat)M_PI - 0.1, 0);
    CGContextStrokePath(ctx);
}

// 6b. Dual overlapping windows for Cmd-Tab Switcher
static inline void sb_mc_switcher(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 5.0, 2.2, 9.2, 7.4, 1.7, p.blue_r, p.blue_g, p.blue_b, 0.34);
    sb_stroke_rrect(ctx, 5.0, 2.2, 9.2, 7.4, 1.7, 0.75, p.blue_r, p.blue_g, p.blue_b, 0.76);
    sb_fill_rrect(ctx, 1.8, 5.8, 9.8, 7.8, 1.8, p.teal_r, p.teal_g, p.teal_b, 0.42);
    sb_stroke_rrect(ctx, 1.8, 5.8, 9.8, 7.8, 1.8, 0.9, p.teal_r, p.teal_g, p.teal_b, 0.96);
    sb_fill_rrect(ctx, 1.8, 5.8, 9.8, 2.4, 1.4, p.teal_r, p.teal_g, p.teal_b, 0.95);
    sb_fill_circle(ctx, 3.6, 7.0, 0.55, p.red_r, p.red_g, p.red_b, 1.0);
    sb_fill_circle(ctx, 5.3, 7.0, 0.55, p.sun_r, p.sun_g, p.sun_b, 1.0);
    sb_fill_circle(ctx, 7.0, 7.0, 0.55, p.green_r, p.green_g, p.green_b, 1.0);
}

// 21. Keyboard / Hotkeys / Command
static inline void sb_mc_keycap(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.1, 2.1, 11.8, 11.8, 2.6, p.iris_r, p.iris_g, p.iris_b, 0.30);
    sb_stroke_rrect(ctx, 2.1, 2.1, 11.8, 11.8, 2.6, 0.9, p.iris_r, p.iris_g, p.iris_b, 0.78);
    sb_stroke_rrect(ctx, 6.4, 6.4, 3.2, 3.2, 0.5, 1.1, p.iris_r, p.iris_g, p.iris_b, 0.98);
    sb_stroke_circle(ctx, 5.3, 5.3, 1.15, 1.05, p.blue_r, p.blue_g, p.blue_b, 0.96);
    sb_stroke_circle(ctx, 10.7, 5.3, 1.15, 1.05, p.blue_r, p.blue_g, p.blue_b, 0.96);
    sb_stroke_circle(ctx, 5.3, 10.7, 1.15, 1.05, p.blue_r, p.blue_g, p.blue_b, 0.96);
    sb_stroke_circle(ctx, 10.7, 10.7, 1.15, 1.05, p.blue_r, p.blue_g, p.blue_b, 0.96);
}

// 21b. Caps Lock / Hyperkey (distinct upward arrow + bottom bar)
static inline void sb_mc_capslock(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.1, 2.1, 11.8, 11.8, 2.6, p.iris_r, p.iris_g, p.iris_b, 0.30);
    sb_stroke_rrect(ctx, 2.1, 2.1, 11.8, 11.8, 2.6, 0.9, p.iris_r, p.iris_g, p.iris_b, 0.80);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 8.0, 4.1);
    CGContextAddLineToPoint(ctx, 11.5, 7.6);
    CGContextAddLineToPoint(ctx, 9.7, 7.6);
    CGContextAddLineToPoint(ctx, 9.7, 9.7);
    CGContextAddLineToPoint(ctx, 6.3, 9.7);
    CGContextAddLineToPoint(ctx, 6.3, 7.6);
    CGContextAddLineToPoint(ctx, 4.5, 7.6);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.iris_r, p.iris_g, p.iris_b, 0.98);
    CGContextFillPath(ctx);
    sb_fill_rrect(ctx, 6.1, 10.6, 3.8, 1.5, 0.65, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

// 22. Code / Terminal
static inline void sb_mc_code(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 1.9, 2.9, 12.2, 10.2, 2.2, p.iris_r, p.iris_g, p.iris_b, 0.28);
    sb_stroke_rrect(ctx, 1.9, 2.9, 12.2, 10.2, 2.2, 0.85, p.iris_r, p.iris_g, p.iris_b, 0.68);
    CGContextSetLineWidth(ctx, 1.35);
    CGContextSetRGBStrokeColor(ctx, p.green_r, p.green_g, p.green_b, 0.98);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 4.6, 5.8);
    CGContextAddLineToPoint(ctx, 7.1, 8.0);
    CGContextAddLineToPoint(ctx, 4.6, 10.2);
    CGContextStrokePath(ctx);
    sb_line(ctx, 8.0, 10.2, 11.4, 10.2, 1.4, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

// 23. Camera & Photo
static inline void sb_mc_camera(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 5.6, 2.4, 4.8, 2.2, 0.9, p.red_r, p.red_g, p.red_b, 0.86);
    sb_fill_rrect(ctx, 1.8, 4.0, 12.4, 9.2, 2.2, p.red_r, p.red_g, p.red_b, 0.34);
    sb_stroke_rrect(ctx, 1.8, 4.0, 12.4, 9.2, 2.2, 0.7, p.red_r, p.red_g, p.red_b, 0.72);
    sb_fill_circle(ctx, 8.0, 8.6, 3.0, p.blue_r, p.blue_g, p.blue_b, 0.86);
    sb_fill_circle(ctx, 8.0, 8.6, 1.5, p.teal_r, p.teal_g, p.teal_b, 0.96);
    sb_fill_circle(ctx, 7.2, 7.8, 0.65, 1.0, 1.0, 1.0, 0.92);
    sb_fill_circle(ctx, 12.1, 5.8, 0.75, p.sun_r, p.sun_g, p.sun_b, 1.0);
}

static inline void sb_mc_photo(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 1.9, 2.8, 12.2, 10.4, 2.1, p.sun_r, p.sun_g, p.sun_b, 0.28);
    sb_stroke_rrect(ctx, 1.9, 2.8, 12.2, 10.4, 2.1, 0.7, p.sun_r, p.sun_g, p.sun_b, 0.68);
    sb_fill_circle(ctx, 5.3, 6.0, 1.35, p.sun_r, p.sun_g, p.sun_b, 1.0);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 2.6, 12.2);
    CGContextAddLineToPoint(ctx, 6.6, 8.1);
    CGContextAddLineToPoint(ctx, 9.2, 10.6);
    CGContextAddLineToPoint(ctx, 11.2, 8.7);
    CGContextAddLineToPoint(ctx, 13.4, 12.2);
    CGContextClosePath(ctx);
    CGContextSetRGBFillColor(ctx, p.teal_r, p.teal_g, p.teal_b, 0.88);
    CGContextFillPath(ctx);
}

// 24. Link (dual-tone sapphire + teal chain)
static inline void sb_mc_link(CGContextRef ctx, SbPalette p) {
    CGContextSaveGState(ctx);
    CGContextTranslateCTM(ctx, 8.0, 8.0);
    CGContextRotateCTM(ctx, -(CGFloat)M_PI_4);
    sb_stroke_rrect(ctx, -5.8, -2.5, 6.6, 5.0, 2.5, 1.5, p.blue_r, p.blue_g, p.blue_b, 0.96);
    sb_stroke_rrect(ctx, -0.8, -2.5, 6.6, 5.0, 2.5, 1.5, p.teal_r, p.teal_g, p.teal_b, 0.96);
    CGContextRestoreGState(ctx);
}

// 25. Dock / Menu Bar / Launch at Login
static inline void sb_mc_dock(CGContextRef ctx, SbPalette p, bool is_menubar) {
    sb_fill_rrect(ctx, 1.8, 2.8, 12.4, 10.4, 2.1, p.blue_r, p.blue_g, p.blue_b, 0.26);
    sb_stroke_rrect(ctx, 1.8, 2.8, 12.4, 10.4, 2.1, 0.75, p.blue_r, p.blue_g, p.blue_b, 0.72);
    if (is_menubar) {
        sb_fill_rrect(ctx, 1.8, 2.8, 12.4, 2.9, 1.4, p.blue_r, p.blue_g, p.blue_b, 0.94);
        sb_fill_circle(ctx, 8.5, 4.25, 0.72, p.red_r, p.red_g, p.red_b, 1.0);
        sb_fill_circle(ctx, 10.4, 4.25, 0.72, p.sun_r, p.sun_g, p.sun_b, 1.0);
        sb_fill_circle(ctx, 12.3, 4.25, 0.72, p.green_r, p.green_g, p.green_b, 1.0);
    } else {
        sb_fill_rrect(ctx, 3.2, 9.6, 9.6, 2.4, 1.0, p.blue_r, p.blue_g, p.blue_b, 0.55);
        sb_fill_circle(ctx, 5.4, 10.8, 0.75, p.red_r, p.red_g, p.red_b, 1.0);
        sb_fill_circle(ctx, 8.0, 10.8, 0.75, p.sun_r, p.sun_g, p.sun_b, 1.0);
        sb_fill_circle(ctx, 10.6, 10.8, 0.75, p.green_r, p.green_g, p.green_b, 1.0);
    }
}

static inline void sb_mc_launch(CGContextRef ctx, SbPalette p) {
    sb_fill_rrect(ctx, 2.2, 3.0, 10.4, 10.4, 2.4, p.green_r, p.green_g, p.green_b, 0.30);
    sb_stroke_rrect(ctx, 2.2, 3.0, 10.4, 10.4, 2.4, 0.85, p.green_r, p.green_g, p.green_b, 0.78);
    sb_line(ctx, 5.8, 9.8, 12.4, 3.2, 1.55, p.green_r, p.green_g, p.green_b, 1.0);
    CGContextSetLineWidth(ctx, 1.55);
    CGContextSetRGBStrokeColor(ctx, p.sun_r, p.sun_g, p.sun_b, 1.0);
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, 8.6, 3.2);
    CGContextAddLineToPoint(ctx, 12.4, 3.2);
    CGContextAddLineToPoint(ctx, 12.4, 7.0);
    CGContextStrokePath(ctx);
}

static inline bool custom_draw_rich_color_icon(const char *name, CGContextRef ctx, CGFloat w, CGFloat h, uint32_t rgb24) {
    if (!name || name[0] == '\0') return false;
    const CGFloat s = (w < h ? w : h) / 16.0;
    SbPalette p = sb_make_palette(rgb24);
    CGContextSaveGState(ctx);
    CGContextTranslateCTM(ctx, (w - 16.0 * s) * 0.5, (h + 16.0 * s) * 0.5);
    CGContextScaleCTM(ctx, s, -s);
    CGContextSetLineCap(ctx, kCGLineCapRound);
    CGContextSetLineJoin(ctx, kCGLineJoinRound);

    bool ok = true;
    if (sb_eq(name, "sb.weather") || sb_eq(name, "cloud.sun") || sb_eq(name, "cloud.sun.fill")) {
        sb_mc_weather(ctx, p);
    } else if (sb_eq(name, "sb.schedule") || sb_eq(name, "calendar") || sb_eq(name, "calendar.circle")) {
        sb_mc_calendar(ctx, p);
    } else if (sb_eq(name, "sb.calculator") || sb_eq(name, "equal") || sb_eq(name, "equal.square.fill") || sb_eq(name, "plus.forwardslash.minus")) {
        sb_mc_calculator(ctx, p);
    } else if (sb_eq(name, "sb.color-picker") || sb_eq(name, "eyedropper") || sb_eq(name, "eyedropper.halffull")) {
        sb_mc_color_picker(ctx, p);
    } else if (sb_eq(name, "sb.clipboard") || sb_eq(name, "sb.paste-deck") || sb_eq(name, "doc.on.clipboard") || sb_eq(name, "doc.on.clipboard.fill") || sb_eq(name, "list.bullet.clipboard")) {
        sb_mc_clipboard(ctx, p);
    } else if (sb_eq(name, "sb.windows") || sb_eq(name, "macwindow") || sb_eq(name, "rectangle.split.2x1") || sb_eq(name, "rectangle.inset.filled") || sb_eq(name, "rectangle.expand.vertical")) {
        sb_mc_window(ctx, p);
    } else if (sb_eq(name, "macwindow.on.rectangle")) {
        sb_mc_switcher(ctx, p);
    } else if (sb_eq(name, "sb.uninstall") || sb_eq(name, "trash") || sb_eq(name, "trash.fill")) {
        sb_mc_trash(ctx, p);
    } else if (sb_eq(name, "sb.timers") || sb_eq(name, "timer")) {
        sb_mc_timer(ctx, p, false);
    } else if (sb_eq(name, "clock") || sb_eq(name, "clock.fill") || sb_eq(name, "clock.arrow.circlepath")) {
        sb_mc_timer(ctx, p, true);
    } else if (sb_eq(name, "paintpalette") || sb_eq(name, "paintpalette.fill") || sb_eq(name, "swatchpalette") || sb_eq(name, "swatchpalette.fill")) {
        sb_mc_palette(ctx, p);
    } else if (sb_eq(name, "globe")) {
        sb_mc_globe(ctx, p);
    } else if (sb_eq(name, "sb.widgets") || sb_eq(name, "square.grid.2x2") || sb_eq(name, "square.grid.2x2.fill")) {
        sb_mc_widgets(ctx, p);
    } else if (sb_eq(name, "sun.max") || sb_eq(name, "sun.max.fill")) {
        sb_mc_sun(ctx, p);
    } else if (sb_eq(name, "sb.dark-mode") || sb_eq(name, "circle.lefthalf.filled")) {
        sb_mc_dark_mode(ctx, p);
    } else if (sb_eq(name, "sb.chat") || sb_eq(name, "sb.opencode") || sb_eq(name, "bubble.left.and.text.bubble.right") || sb_eq(name, "bubble.left.and.bubble.right") || sb_eq(name, "bubble.left.and.bubble.right.fill")) {
        sb_mc_chat(ctx, p);
    } else if (sb_eq(name, "sb.secrets") || sb_eq(name, "sb.lock") || sb_eq(name, "lock") || sb_eq(name, "lock.fill") || sb_eq(name, "lock.shield") || sb_eq(name, "lock.shield.fill")) {
        sb_mc_shield(ctx, p, true);
    } else if (sb_eq(name, "shield") || sb_eq(name, "shield.fill") || sb_eq(name, "checkmark.shield") || sb_eq(name, "checkmark.shield.fill")) {
        sb_mc_shield(ctx, p, false);
    } else if (sb_eq(name, "bell.badge") || sb_eq(name, "bell.badge.fill")) {
        sb_mc_bell(ctx, p);
    } else if (sb_eq(name, "music.note")) {
        sb_mc_music(ctx, p);
    } else if (sb_eq(name, "sb.audio") || sb_eq(name, "speaker.wave.2") || sb_eq(name, "speaker.wave.2.fill")) {
        sb_mc_speaker(ctx, p);
    } else if (sb_eq(name, "sb.files") || sb_eq(name, "folder") || sb_eq(name, "folder.fill")) {
        sb_mc_folder(ctx, p);
    } else if (sb_eq(name, "sb.snippets") || sb_eq(name, "text.quote")) {
        sb_mc_doc(ctx, p, true);
    } else if (sb_eq(name, "doc.text") || sb_eq(name, "doc.text.fill")) {
        sb_mc_doc(ctx, p, false);
    } else if (sb_eq(name, "sb.settings") || sb_eq(name, "gearshape") || sb_eq(name, "gearshape.fill") || sb_eq(name, "gear")) {
        sb_mc_gear(ctx, p);
    } else if (sb_eq(name, "slider.horizontal.3")) {
        sb_mc_sliders(ctx, p);
    } else if (sb_eq(name, "sb.emoji") || sb_eq(name, "face.smiling") || sb_eq(name, "face.smiling.inverse")) {
        sb_mc_emoji(ctx, p);
    } else if (sb_eq(name, "dollarsign.circle")) {
        sb_mc_currency(ctx, p);
    } else if (sb_eq(name, "chart.line.uptrend.xyaxis") || sb_eq(name, "chart.bar") || sb_eq(name, "chart.bar.fill")) {
        sb_mc_chart(ctx, p);
    } else if (sb_eq(name, "sb.keyboard") || sb_eq(name, "command.square") || sb_eq(name, "keyboard") || sb_eq(name, "keyboard.fill")) {
        sb_mc_keycap(ctx, p);
    } else if (sb_eq(name, "capslock") || sb_eq(name, "capslock.fill")) {
        sb_mc_capslock(ctx, p);
    } else if (sb_eq(name, "chevron.left.forwardslash.chevron.right") || sb_eq(name, "terminal") || sb_eq(name, "terminal.fill") || sb_eq(name, "sb.scripts")) {
        sb_mc_code(ctx, p);
    } else if (sb_eq(name, "sb.camera") || sb_eq(name, "camera") || sb_eq(name, "camera.fill")) {
        sb_mc_camera(ctx, p);
    } else if (sb_eq(name, "photo") || sb_eq(name, "photo.fill") || sb_eq(name, "photo.on.rectangle")) {
        sb_mc_photo(ctx, p);
    } else if (sb_eq(name, "link") || sb_eq(name, "link.badge.plus") || sb_eq(name, "sb.quicklinks")) {
        sb_mc_link(ctx, p);
    } else if (sb_eq(name, "dock.rectangle") || sb_eq(name, "sb.dock-bar")) {
        sb_mc_dock(ctx, p, false);
    } else if (sb_eq(name, "menubar.rectangle")) {
        sb_mc_dock(ctx, p, true);
    } else if (sb_eq(name, "arrow.up.forward.app")) {
        sb_mc_launch(ctx, p);
    } else {
        ok = false;
    }

    CGContextRestoreGState(ctx);
    return ok;
}

static inline bool custom_sf_prefers_native_multicolor(const char *name) {
    if (!name) return false;
    return sb_eq(name, "folder.badge.plus") || sb_eq(name, "calendar.badge.plus")
        || sb_eq(name, "clock.badge.checkmark") || sb_eq(name, "text.badge.xmark")
        || sb_eq(name, "exclamationmark.triangle.fill") || sb_eq(name, "arrow.down.circle.fill")
        || sb_eq(name, "arrow.up.forward.app.fill")
        || sb_eq(name, "person.crop.circle.fill") || sb_eq(name, "link.circle.fill")
        || sb_eq(name, "magnifyingglass.circle.fill") || sb_eq(name, "arrow.triangle.2.circlepath.circle.fill")
        || sb_eq(name, "widget.small.badge.plus") || sb_eq(name, "cloud.rain.fill")
        || sb_eq(name, "cloud.bolt.rain.fill") || sb_eq(name, "cloud.snow.fill")
        || sb_eq(name, "cloud.fog.fill") || sb_eq(name, "cloud.moon.fill") || sb_eq(name, "cloud.moon.rain.fill");
}

static inline bool custom_sf_try_fill_variant(const char *name) {
    if (!name) return false;
    size_t len = strlen(name);
    if (len >= 5 && strcmp(name + len - 5, ".fill") == 0) return false;
    if (strncmp(name, "sb.", 3) == 0 || strncmp(name, "arrow.", 6) == 0 || strncmp(name, "chevron.", 8) == 0) return false;
    if (sb_eq(name, "magnifyingglass") || sb_eq(name, "link") || sb_eq(name, "globe")
        || sb_eq(name, "text.quote") || sb_eq(name, "return") || sb_eq(name, "accessibility")
        || sb_eq(name, "repeat") || sb_eq(name, "eye.slash.circle") || sb_eq(name, "switchblade.mark")) return false;
    return true;
}

#endif // __APPLE__
#endif // CUSTOM_COLOR_ICONS_MAC_H
