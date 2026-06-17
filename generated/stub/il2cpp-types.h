#pragma once

#include <cstdint>

struct Il2CppClass;
struct Il2CppObject;
struct Il2CppDomain;
struct Il2CppThread;
struct Il2CppAssembly;
struct Il2CppImage;
struct Il2CppType;
struct Il2CppString;

struct MethodInfo {
    Il2CppClass* klass;
    const char* name;
    void* methodPointer;
};

struct Il2CppObject {
    Il2CppClass* klass;
    void* monitor;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

enum class DamageType : int32_t {
    Normal = 0,
    Crash = 1,
    Starve = 2,
    Radiation = 3,
    Acid = 4,
    Heat = 5,
    Cold = 6,
    Pressure = 7,
    Explosion = 8,
    Unknown = 99
};

struct Oxygen {
    Il2CppObject obj;
    struct {
        float oxygen;
        float maxOxygen;
    } fields;
};

struct LiveMixin {
    Il2CppObject obj;
    struct {
        float health;
        float maxHealth;
        bool invincible;
    } fields;
};

struct Player {
    Il2CppObject obj;
    struct {
        Oxygen* oxygen;
        LiveMixin* liveMixin;
    } fields;
};
