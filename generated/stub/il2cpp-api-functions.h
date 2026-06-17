#pragma once

#include "il2cpp-types.h"

extern Il2CppDomain* (*il2cpp_domain_get)();
extern Il2CppThread* (*il2cpp_thread_attach)(Il2CppDomain* domain);
extern Il2CppThread* (*il2cpp_thread_detach)(Il2CppThread* thread);
extern const Il2CppAssembly** (*il2cpp_domain_get_assemblies)(Il2CppDomain* domain, size_t* size);
extern const Il2CppImage* (*il2cpp_assembly_get_image)(const Il2CppAssembly* assembly);
extern Il2CppClass* (*il2cpp_class_from_name)(const Il2CppImage* image, const char* namespaze, const char* name);
