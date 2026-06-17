add_executable(oxygen_logger_example
    main.cpp
)

target_include_directories(oxygen_logger_example
    PRIVATE
        ${CMAKE_SOURCE_DIR}/sdk/include
        ${BRIDGENAUTICA_GENERATED_DIR}
)

# API usage lives in core/src/bootstrap.cpp when the DLL is injected.
