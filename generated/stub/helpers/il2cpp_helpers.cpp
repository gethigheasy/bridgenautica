#include "il2cpp_helpers.h"

#include <cstdio>

#include "../il2cpp-functions.h"
#include "../il2cpp-api-functions.h"

static Player* Stub_Player__get_main(MethodInfo*) {
    static Player player{};
    static Oxygen oxygen{};
    static LiveMixin liveMixin{};

    oxygen.fields.oxygen = 100.f;
    oxygen.fields.maxOxygen = 100.f;
    liveMixin.fields.health = 100.f;
    liveMixin.fields.maxHealth = 100.f;
    player.fields.oxygen = &oxygen;
    player.fields.liveMixin = &liveMixin;
    return &player;
}

static float Stub_Oxygen__get_Oxygen(Oxygen* self, MethodInfo*) {
    return self ? self->fields.oxygen : 0.f;
}

static float Stub_LiveMixin__get_health(LiveMixin* self, MethodInfo*) {
    return self ? self->fields.health : 0.f;
}

static void Stub_LiveMixin__TakeDamage(LiveMixin*, float, Vector3, DamageType, MethodInfo*) {}
static void Stub_Player__Update(Player*, MethodInfo*) {}

Player* (*Player__get_main)(MethodInfo* method) = Stub_Player__get_main;
float (*Oxygen__get_Oxygen)(Oxygen* __this, MethodInfo* method) = Stub_Oxygen__get_Oxygen;
float (*LiveMixin__get_health)(LiveMixin* __this, MethodInfo* method) = Stub_LiveMixin__get_health;
void (*LiveMixin__TakeDamage)(LiveMixin* __this, float damage, Vector3 position, DamageType type, MethodInfo* method) =
    Stub_LiveMixin__TakeDamage;
void (*Player__Update)(Player* __this, MethodInfo* method) = Stub_Player__Update;

Il2CppDomain* (*il2cpp_domain_get)() = nullptr;
Il2CppThread* (*il2cpp_thread_attach)(Il2CppDomain* domain) = nullptr;
Il2CppThread* (*il2cpp_thread_detach)(Il2CppThread* thread) = nullptr;
const Il2CppAssembly** (*il2cpp_domain_get_assemblies)(Il2CppDomain* domain, size_t* size) = nullptr;
const Il2CppImage* (*il2cpp_assembly_get_image)(const Il2CppAssembly* assembly) = nullptr;
Il2CppClass* (*il2cpp_class_from_name)(const Il2CppImage* image, const char* namespaze, const char* name) = nullptr;

void il2cppi_new_console() {
    AllocConsole();
    FILE* stream = nullptr;
    freopen_s(&stream, "CONOUT$", "w", stdout);
    freopen_s(&stream, "CONOUT$", "w", stderr);
    freopen_s(&stream, "CONIN$", "r", stdin);
    std::cout << "[Bridgenautica] Debug console ready (stub mode)." << std::endl;
}

Il2CppThread* il2cppi_get_thread_attach(Il2CppDomain*) {
    return nullptr;
}

uintptr_t il2cppi_get_game_assembly_base() {
    return reinterpret_cast<uintptr_t>(GetModuleHandleA("GameAssembly.dll"));
}
