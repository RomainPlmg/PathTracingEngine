file(GLOB SRC "*.cpp")

add_library(Platform STATIC ${SRC})
target_link_libraries(Platform PRIVATE Core SDL3_shadercross::SDL3_shadercross PUBLIC SDL3::SDL3)
target_include_directories(Platform PUBLIC ${PROJECT_SOURCE_DIR}/include/Platform)

# ============================================================================
# Compilation properties
# ============================================================================
target_compile_features(Platform PUBLIC cxx_std_23)

# Warnings
if (MSVC)
    target_compile_options(Platform PRIVATE /W4)
else ()
    target_compile_options(Platform PRIVATE -Wall -Wextra -Wpedantic)
endif ()