#pragma once

#include "il2cpp-functions.h"
#include "il2cpp-types.h"

namespace Subnautica::Player {

inline ::Player* GetLocal() {
    if (Player__get_main == nullptr) {
        return nullptr;
    }
    return Player__get_main(nullptr);
}

inline float GetOxygen() {
    ::Player* player = GetLocal();
    if (player == nullptr || player->fields.oxygen == nullptr || Oxygen__get_Oxygen == nullptr) {
        return 0.f;
    }
    return Oxygen__get_Oxygen(player->fields.oxygen, nullptr);
}

inline float GetHealth() {
    ::Player* player = GetLocal();
    if (player == nullptr || player->fields.liveMixin == nullptr || LiveMixin__get_health == nullptr) {
        return 0.f;
    }
    return LiveMixin__get_health(player->fields.liveMixin, nullptr);
}

} // namespace Subnautica::Player
