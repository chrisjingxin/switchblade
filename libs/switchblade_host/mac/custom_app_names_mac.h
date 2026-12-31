// Localized bundle names and pinyin aliases for macOS app search (TinyCast-style aliases).
#pragma once
#import <Foundation/Foundation.h>
#import <CoreFoundation/CoreFoundation.h>
#include "switchblade_mac_util.h"

static inline BOOL sb_custom_name_has_han(NSString *s) {
    if (!s) return NO;
    for (NSUInteger i = 0; i < s.length; i++) {
        unichar c = [s characterAtIndex:i];
        if ((c >= 0x3400 && c <= 0x4DBF) || (c >= 0x4E00 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF)) return YES;
    }
    return NO;
}

static inline BOOL sb_custom_alt_has(NSArray<NSString *> *alts, NSString *candidate) {
    for (NSString *v in alts) {
        if ([v caseInsensitiveCompare:candidate] == NSOrderedSame) return YES;
    }
    return NO;
}

static inline void sb_custom_add_alt(NSMutableArray<NSString *> *alts, NSString *raw, NSString *stem) {
    if (!raw || raw.length == 0 || alts.count >= 24) return;
    NSString *clean = g2_tsv_field_ns(raw, 100);
    if (clean.length == 0) return;
    if (stem.length > 0 && [clean caseInsensitiveCompare:stem] == NSOrderedSame) return;
    if (sb_custom_alt_has(alts, clean)) return;
    [alts addObject:clean];
}

// Index full pinyin and pinyin initials for a Chinese name, as TinyCast does for every non-Latin name.
static inline void sb_custom_add_pinyin_forms(NSMutableArray<NSString *> *alts, NSString *name, NSString *stem) {
    if (!sb_custom_name_has_han(name)) return;
    NSMutableString *latin = [name mutableCopy];
    CFRange range = CFRangeMake(0, (CFIndex)latin.length);
    if (!CFStringTransform((__bridge CFMutableStringRef)latin, &range, kCFStringTransformMandarinLatin, false)) return;
    range = CFRangeMake(0, (CFIndex)latin.length);
    if (!CFStringTransform((__bridge CFMutableStringRef)latin, &range, kCFStringTransformStripDiacritics, false)) return;
    NSString *low = [latin lowercaseString];
    NSCharacterSet *keep = [NSCharacterSet alphanumericCharacterSet];
    NSCharacterSet *drop = [keep invertedSet];
    NSMutableString *joined = [NSMutableString string];
    NSMutableString *initials = [NSMutableString string];
    NSUInteger words = 0;
    for (NSString *part in [low componentsSeparatedByCharactersInSet:drop]) {
        if (part.length == 0) continue;
        [joined appendString:part];
        [initials appendFormat:@"%C", [part characterAtIndex:0]];
        words++;
    }
    if (joined.length == 0 || [joined isEqualToString:[name lowercaseString]]) return;
    sb_custom_add_alt(alts, joined, stem);
    if (words > 1 && initials.length > 0) sb_custom_add_alt(alts, initials, stem);
}

static inline NSArray<NSString *> *sb_custom_preferred_language_codes(void) {
    NSMutableArray<NSString *> *codes = [NSMutableArray array];
    NSMutableArray<NSString *> *tags = [NSMutableArray array];
    for (NSString *tag in [NSLocale preferredLanguages]) {
        if (tag.length > 0) [tags addObject:tag];
    }
    if (![tags containsObject:@"en"]) [tags addObject:@"en"];
    for (NSString *tag in tags) {
        NSArray<NSString *> *parts = [tag componentsSeparatedByString:@"-"];
        NSMutableArray<NSString *> *forms = [NSMutableArray arrayWithObject:tag];
        if (parts.count >= 2) {
            [forms addObject:[NSString stringWithFormat:@"%@-%@", parts[0], parts[1]]];
            [forms addObject:[NSString stringWithFormat:@"%@_%@", parts[0], parts[1]]];
        }
        if (parts.count >= 3) {
            [forms addObject:[NSString stringWithFormat:@"%@-%@", parts[0], parts[2]]];
            [forms addObject:[NSString stringWithFormat:@"%@_%@", parts[0], parts[2]]];
        }
        if (parts.count >= 1) [forms addObject:parts[0]];
        for (NSString *f in forms) {
            NSString *u = [f stringByReplacingOccurrencesOfString:@"-" withString:@"_"];
            for (NSString *v in @[f, u]) {
                if (v.length > 0 && ![codes containsObject:v]) [codes addObject:v];
            }
        }
    }
    return codes;
}

static inline NSArray<NSString *> *sb_custom_language_codes(void) {
    NSMutableArray<NSString *> *codes = [NSMutableArray arrayWithArray:sb_custom_preferred_language_codes()];
    for (NSString *tag in @[@"zh-Hans", @"zh-Hant", @"zh_CN", @"zh_TW"]) {
        if (![codes containsObject:tag]) [codes addObject:tag];
    }
    return codes;
}

static inline NSDictionary *sb_custom_read_loctable(NSString *resources) {
    if (resources.length == 0) return nil;
    NSData *data = [NSData dataWithContentsOfFile:[resources stringByAppendingPathComponent:@"InfoPlist.loctable"]];
    if (!data) return nil;
    id pl = [NSPropertyListSerialization propertyListWithData:data options:NSPropertyListImmutable format:NULL error:nil];
    return [pl isKindOfClass:[NSDictionary class]] ? (NSDictionary *)pl : nil;
}

static inline NSDictionary *sb_custom_localized_dict(NSString *resources, NSDictionary *loctable, NSString *code) {
    NSDictionary *dict = nil;
    NSString *lproj = [code stringByAppendingString:@".lproj"];
    NSData *data = [NSData dataWithContentsOfFile:[resources stringByAppendingPathComponent:[lproj stringByAppendingPathComponent:@"InfoPlist.strings"]]];
    if (data) {
        id pl = [NSPropertyListSerialization propertyListWithData:data options:NSPropertyListImmutable format:NULL error:nil];
        if ([pl isKindOfClass:[NSDictionary class]]) dict = (NSDictionary *)pl;
    }
    NSDictionary *fromTable = loctable[code];
    if ([fromTable isKindOfClass:[NSDictionary class]]) {
        NSMutableDictionary *merged = [NSMutableDictionary dictionary];
        if (dict) [merged addEntriesFromDictionary:dict];
        [merged addEntriesFromDictionary:fromTable];
        dict = merged;
    }
    return dict;
}

// The preferred-language localized name shown as the app's row title; falls back to the file stem.
static inline NSString *sb_custom_localized_display_name(NSString *bundlePath, NSString *stem) {
    NSString *resources = [bundlePath stringByAppendingPathComponent:@"Contents/Resources"];
    NSDictionary *loctable = sb_custom_read_loctable(resources);
    for (NSString *code in sb_custom_preferred_language_codes()) {
        NSDictionary *dict = sb_custom_localized_dict(resources, loctable, code);
        if (!dict) continue;
        for (NSString *key in @[@"CFBundleDisplayName", @"CFBundleName"]) {
            id v = dict[key];
            if ([v isKindOfClass:[NSString class]]) {
                NSString *name = g2_tsv_field_ns((NSString *)v, 100);
                if (name.length > 0) return name;
            }
        }
    }
    return stem;
}

static inline void sb_custom_collect_localized_names(NSMutableArray<NSString *> *out, NSDictionary *info, NSString *resources, NSString *stem) {
    if (resources.length == 0) return;
    NSDictionary *loctable = sb_custom_read_loctable(resources);
    for (NSString *code in sb_custom_language_codes()) {
        NSDictionary *dict = sb_custom_localized_dict(resources, loctable, code);
        if (!dict) continue;
        for (NSString *key in @[@"CFBundleDisplayName", @"CFBundleName"]) {
            id v = dict[key];
            if ([v isKindOfClass:[NSString class]]) {
                NSString *name = g2_tsv_field_ns((NSString *)v, 100);
                if (name.length > 0 && [name caseInsensitiveCompare:stem] != NSOrderedSame && ![out containsObject:name]) {
                    [out addObject:name];
                }
            }
        }
    }
    // The base Info.plist can also carry the Chinese name (some apps do not localize through .strings).
    for (NSString *key in @[@"CFBundleDisplayName", @"CFBundleName"]) {
        id v = info[key];
        if ([v isKindOfClass:[NSString class]]) {
            NSString *name = g2_tsv_field_ns((NSString *)v, 100);
            if (name.length > 0 && [name caseInsensitiveCompare:stem] != NSOrderedSame && ![out containsObject:name]) {
                [out addObject:name];
            }
        }
    }
}

// Append the file stem, localized aliases and pinyin forms for the display title and every alias.
static inline void sb_custom_append_search_names(NSMutableArray<NSString *> *alts, NSDictionary *info, NSString *bundlePath, NSString *displayTitle, NSString *stem) {
    NSString *resources = [bundlePath stringByAppendingPathComponent:@"Contents/Resources"];
    // Upstream's localized-name collector may already have added the localized display title as
    // an alternate; it is the row title now, so keep it out of the alias list.
    if (displayTitle.length > 0) {
        for (NSInteger i = (NSInteger)alts.count - 1; i >= 0; i--) {
            if ([alts[(NSUInteger)i] caseInsensitiveCompare:displayTitle] == NSOrderedSame) {
                [alts removeObjectAtIndex:(NSUInteger)i];
            }
        }
    }
    if (displayTitle.length > 0 && [displayTitle caseInsensitiveCompare:stem] != NSOrderedSame) {
        sb_custom_add_alt(alts, stem, displayTitle);
    }
    NSMutableArray<NSString *> *extra = [NSMutableArray array];
    sb_custom_collect_localized_names(extra, info, resources, stem);
    NSMutableArray<NSString *> *sources = [NSMutableArray array];
    if (stem.length > 0) [sources addObject:stem];
    if (displayTitle.length > 0 && ![sources containsObject:displayTitle]) [sources addObject:displayTitle];
    [sources addObjectsFromArray:alts];
    for (NSString *name in extra) {
        sb_custom_add_alt(alts, name, displayTitle);
        [sources addObject:name];
    }
    for (NSString *name in sources) {
        sb_custom_add_pinyin_forms(alts, name, displayTitle);
    }
}
