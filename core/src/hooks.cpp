#include "pch-il2cpp.h"

#include <MinHook.h>

#include <bridgenautica/hooks.hpp>
#include <bridgenautica/hook.hpp>
#include <bridgenautica/subnautica/live_mixin.hpp>

#include <iostream>

namespace Bridgenautica::Hooks {

namespace {

using LiveMixin_TakeDamage_t = void (*)(LiveMixin*, float, Vector3, DamageType, MethodInfo*);
LiveMixin_TakeDamage_t orig_LiveMixin_TakeDamage = nullptr;

void Hook_LiveMixin_TakeDamage(LiveMixin* self, float damage, Vector3 position, DamageType type, MethodInfo* method) {
    damage = Subnautica::LiveMixin::ApplyDamageMultiplier(damage);
    if (orig_LiveMixin_TakeDamage != nullptr) {
        orig_LiveMixin_TakeDamage(self, damage, position, type, method);
    }
}

} // namespace

void InstallAll() {
    if (LiveMixin__TakeDamage != nullptr) {
        if (Hook::Install(LiveMixin__TakeDamage, &Hook_LiveMixin_TakeDamage, &orig_LiveMixin_TakeDamage)) {
            std::cout << "[Bridgenautica] LiveMixin::TakeDamage hook installed." << std::endl;
        } else {
            std::cerr << "[Bridgenautica] Failed to hook LiveMixin::TakeDamage." << std::endl;
        }
    }
}

void RemoveAll() {
    if (LiveMixin__TakeDamage != nullptr) {
        MH_DisableHook(reinterpret_cast<LPVOID>(LiveMixin__TakeDamage));
        MH_RemoveHook(reinterpret_cast<LPVOID>(LiveMixin__TakeDamage));
    }
}

} // namespace Bridgenautica::Hooks
