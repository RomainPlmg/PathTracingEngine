cmake_minimum_required(VERSION 3.30.0)
project(PlasmaEffect
        VERSION 0.1.0
        DESCRIPTION "A software path tracer"
        LANGUAGES C CXX)

include(FetchContent)

# ============================================================================
# C++ Configuration
# ============================================================================
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# Dependencies
# ============================================================================
# SDL3
find_package(SDL3 3.4.0 QUIET)
if (NOT SDL3_FOUND)
    message(STATUS "SDL3 not found, download via FetchContent...")
    FetchContent_Declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-3.4.18
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
    )
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SDL3)
endif ()

# SPDLOG
FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.x
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(spdlog)

# GLM
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.3
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(glm)

add_subdirectory(src/App)
add_subdirectory(src/Core)
add_subdirectory(src/Gpu)
add_subdirectory(src/Platform)
add_subdirectory(src/Renderer)