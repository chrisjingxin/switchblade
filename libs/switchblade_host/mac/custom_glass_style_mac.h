// Fork-isolated glass style choice. With native glass off, a Clear style tells the window host to use
// system frost (custom_apply_system_frost). Mirrors custom_glass_style_is_clear in
// src/custom/native_glass_ink.blood.
#pragma once
#include <stdbool.h>
#include "switchblade_abi.h"

static inline bool custom_glass_style_is_clear(const SwitchbladeGlassKnobs *k) {
    if (k->glass_opacity > 0.002f) return k->native_style >= 0.5f;
    return k->backdrop_frost > 0.002f && k->fill_alpha <= 0.002f;
}
