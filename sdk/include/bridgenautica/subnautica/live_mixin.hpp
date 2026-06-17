#pragma once

#include "il2cpp-functions.h"
#include "il2cpp-types.h"

namespace Subnautica::LiveMixin {

inline float GetHealth(LiveMixin* self) {
    if (self == nullptr || LiveMixin__get_health == nullptr) {
        return 0.f;
    }
    return LiveMixin__get_health(self, nullptr);
}

inline float g_damageMultiplier = 1.0f;

inline float ApplyDamageMultiplier(float damage) {
    return damage * g_damageMultiplier;
}

inline void SetDamageMultiplier(float multiplier) {
    g_damageMultiplier = multiplier;
}

} // namespace Subnautica::LiveMixin
