file(GLOB SRC "*.cpp")

add_library(Renderer STATIC ${SRC})
target_link_libraries(Renderer PRIVATE Core Platform Gpu imgui PUBLIC glm::glm)
target_include_directories(Renderer PUBLIC ${PROJECT_SOURCE_DIR}/include/Renderer)

# ============================================================================
# Compilation properties
# ============================================================================
target_compile_features(Renderer PUBLIC cxx_std_23)

# Warnings
if (MSVC)
    target_compile_options(Renderer PRIVATE /W4)
else ()
    target_compile_options(Renderer PRIVATE -Wall -Wextra -Wpedantic)
endif ()