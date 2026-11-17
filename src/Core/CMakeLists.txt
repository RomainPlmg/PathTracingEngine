file(GLOB SRC "*.cpp")

add_library(Core STATIC ${SRC})
target_link_libraries(Core PUBLIC spdlog::spdlog)
target_include_directories(Core PUBLIC ${PROJECT_SOURCE_DIR}/include/Core)

# ============================================================================
# Compilation properties
# ============================================================================
target_compile_features(Core PUBLIC cxx_std_23)

# Warnings
if (MSVC)
    target_compile_options(Core PRIVATE /W4)
else ()
    target_compile_options(Core PRIVATE -Wall -Wextra -Wpedantic)
endif ()