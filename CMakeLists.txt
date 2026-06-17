cmake_minimum_required(VERSION 3.20)
project(Bridgenautica VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Bridgenautica requires a 64-bit build (x64).")
endif()

set(BRIDGENAUTICA_GENERATED_DIR "${CMAKE_SOURCE_DIR}/generated/stub" CACHE PATH
    "Path to Il2CppInspector scaffolding output (e.g. generated/subnautica_<build>)")

if(NOT EXISTS "${BRIDGENAUTICA_GENERATED_DIR}/il2cpp-types.h")
    message(FATAL_ERROR "Generated IL2CPP headers not found in: ${BRIDGENAUTICA_GENERATED_DIR}")
endif()

include(cmake/MinHook.cmake)

add_subdirectory(core)
add_subdirectory(examples/oxygen_logger)
