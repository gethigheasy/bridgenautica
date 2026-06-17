add_library(BridgenauticaCore SHARED
    src/dllmain.cpp
    src/init.cpp
    src/hooks.cpp
    src/bootstrap.cpp
    ${BRIDGENAUTICA_GENERATED_DIR}/helpers/il2cpp_helpers.cpp
)

target_include_directories(BridgenauticaCore
    PUBLIC
        ${CMAKE_SOURCE_DIR}/sdk/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/core/include
        ${BRIDGENAUTICA_GENERATED_DIR}
        ${BRIDGENAUTICA_GENERATED_DIR}/helpers
)

target_compile_definitions(BridgenauticaCore
    PRIVATE
        BRIDGENAUTICA_GENERATED_DIR="${BRIDGENAUTICA_GENERATED_DIR}"
)

if(BRIDGENAUTICA_GENERATED_DIR MATCHES "/stub$" OR BRIDGENAUTICA_GENERATED_DIR MATCHES "\\\\stub$")
    target_compile_definitions(BridgenauticaCore PRIVATE BRIDGENAUTICA_STUB_MODE=1)
endif()

target_link_libraries(BridgenauticaCore PUBLIC minhook)

if(MSVC)
    target_compile_options(BridgenauticaCore PRIVATE /W4 /permissive-)
endif()

set_target_properties(BridgenauticaCore PROPERTIES
    OUTPUT_NAME "BridgenauticaCore"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
