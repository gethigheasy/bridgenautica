#pragma once

#include <MinHook.h>

#include <cstdint>

namespace Bridgenautica::Hook {

template <typename Fn>
bool Install(Fn target, Fn detour, Fn* original) {
    if (target == nullptr || detour == nullptr || original == nullptr) {
        return false;
    }

    if (MH_CreateHook(reinterpret_cast<LPVOID>(target),
                      reinterpret_cast<LPVOID>(detour),
                      reinterpret_cast<LPVOID*>(original)) != MH_OK) {
        return false;
    }

    return MH_EnableHook(reinterpret_cast<LPVOID>(target)) == MH_OK;
}

template <typename Fn>
bool Remove(Fn target) {
    if (target == nullptr) {
        return false;
    }

    MH_DisableHook(reinterpret_cast<LPVOID>(target));
    return MH_RemoveHook(reinterpret_cast<LPVOID>(target)) == MH_OK;
}

} // namespace Bridgenautica::Hook
