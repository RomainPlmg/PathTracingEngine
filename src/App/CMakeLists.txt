file(GLOB SRC "*.cpp")

add_executable(PathTracer ${SRC})
target_link_libraries(PathTracer PRIVATE Renderer Gpu Platform Core imgui)
target_include_directories(PathTracer PUBLIC ${PROJECT_SOURCE_DIR}/include/App)

if (NOT SDL3_FOUND)
    add_custom_command(TARGET PathTracer POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:PathTracer>
    )
endif ()

add_slang_shader(PathTracer
        SOURCE ${CMAKE_SOURCE_DIR}/shaders/PathTracing.slang
        ENTRY PathTraceMain
        INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/shaders/include
)

add_slang_shader(PathTracer
        SOURCE ${CMAKE_SOURCE_DIR}/shaders/PostProcessing.slang
        ENTRY PostProcessMain
        INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/shaders/include
)

# ============================================================================
# Compilation properties
# ============================================================================
target_compile_features(PathTracer PUBLIC cxx_std_23)

# Warnings
if (MSVC)
    target_compile_options(PathTracer PRIVATE /W4)
else ()
    target_compile_options(PathTracer PRIVATE -Wall -Wextra -Wpedantic)
endif ()

file(GLOB_RECURSE ASSET_FILES "${CMAKE_SOURCE_DIR}/assets/*")

add_custom_target(CopyAssets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:PathTracer>/assets
        DEPENDS ${ASSET_FILES}
)
add_dependencies(PathTracer CopyAssets)