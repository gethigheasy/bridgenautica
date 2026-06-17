#include "pch-il2cpp.h"

#include <MinHook.h>

#include <bridgenautica/bootstrap.hpp>
#include <bridgenautica/hooks.hpp>
#include <bridgenautica/subnautica/live_mixin.hpp>
#include <bridgenautica/subnautica/player.hpp>

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

namespace Bridgenautica {

namespace {

std::atomic<bool> g_running{true};

void OxygenLoggerLoop() {
    while (g_running.load()) {
        const float oxygen = Subnautica::Player::GetOxygen();
        const float health = Subnautica::Player::GetHealth();
        std::cout << "[oxygen_logger] O2=" << oxygen << " HP=" << health << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

} // namespace

void Bootstrap() {
    std::cout << "[Bridgenautica] Bootstrap starting..." << std::endl;

    const uintptr_t gameAssemblyBase = il2cppi_get_game_assembly_base();
    if (gameAssemblyBase != 0) {
        std::cout << "[Bridgenautica] GameAssembly.dll base: 0x"
                  << std::hex << gameAssemblyBase << std::dec << std::endl;
    } else {
        std::cout << "[Bridgenautica] GameAssembly.dll not loaded (stub/dev mode)." << std::endl;
    }

    Hooks::InstallAll();

    std::thread(OxygenLoggerLoop).detach();

    std::cout << "[Bridgenautica] Bootstrap complete." << std::endl;
}

void ShutdownBootstrap() {
    g_running.store(false);
    Hooks::RemoveAll();
}

} // namespace Bridgenautica
