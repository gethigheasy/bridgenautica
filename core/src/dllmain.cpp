#include <Windows.h>

#include <bridgenautica/init.hpp>

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(module);
        Bridgenautica::Initialize();
        break;
    case DLL_PROCESS_DETACH:
        Bridgenautica::ShutdownRuntime();
        break;
    default:
        break;
    }

    return TRUE;
}

// BOOL é para verificar se algo é verdadeiro ou não;