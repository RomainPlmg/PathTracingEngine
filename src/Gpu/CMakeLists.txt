file(GLOB SRC "*.cpp")

add_library(Gpu STATIC ${SRC})
target_link_libraries(Gpu PRIVATE Platform Core SDL3_shadercross::SDL3_shadercross PUBLIC SDL3::SDL3 glm::glm)
target_include_directories(Gpu PUBLIC ${PROJECT_SOURCE_DIR}/include/Gpu)

# ============================================================================
# Compilation properties
# ============================================================================
target_compile_features(Gpu PUBLIC cxx_std_23)

# Warnings
if (MSVC)
    target_compile_options(Gpu PRIVATE /W4)
else ()
    target_compile_options(Gpu PRIVATE -Wall -Wextra -Wpedantic)
endif ()