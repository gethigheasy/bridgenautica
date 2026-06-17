#include "pch-il2cpp.h"

#include <MinHook.h>

#include <bridgenautica/bootstrap.hpp>
#include <bridgenautica/init.hpp>

#include <iostream>
#include <thread>

namespace Bridgenautica {

namespace {

DWORD WINAPI InitThread(LPVOID) {
    il2cppi_new_console();
    il2cppi_get_thread_attach(nullptr);

    if (MH_Initialize() != MH_OK) {
        std::cerr << "[Bridgenautica] MinHook initialization failed." << std::endl;
        return 1;
    }

    Bootstrap();

    return 0;
}

} // namespace

bool Initialize() {
    const HANDLE thread = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
    if (thread == nullptr) {
        return false;
    }

    CloseHandle(thread);
    return true;
}

void ShutdownRuntime() {
    ShutdownBootstrap();
    MH_Uninitialize();
}

} // namespace Bridgenautica
