include_guard(GLOBAL)

find_program(SLANGC_EXECUTABLE
        NAMES slangc
        HINTS "$ENV{VULKAN_SDK}/Bin" "$ENV{VULKAN_SDK}/bin"
        REQUIRED
)

function(add_slang_shader target)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "SOURCE;ENTRY;STAGE;PROFILE;OUTPUT_DIR" "INCLUDE_DIRS")

    if (NOT TARGET ${target})
        message(FATAL_ERROR "add_slang_shader: '${target}' is not a target")
    endif ()
    if (NOT ARG_SOURCE OR NOT ARG_ENTRY)
        message(FATAL_ERROR "add_slang_shader: SOURCE and ENTRY are required")
    endif ()
    if (NOT ARG_STAGE)
        set(ARG_STAGE compute)
    endif ()
    if (NOT ARG_PROFILE)
        set(ARG_PROFILE spirv_1_0)
    endif ()
    if (NOT ARG_OUTPUT_DIR)
        set(ARG_OUTPUT_DIR shaders)
    endif ()

    cmake_path(ABSOLUTE_PATH ARG_SOURCE BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE source)
    cmake_path(GET source STEM name)

    set(include_flags "")
    foreach (dir IN LISTS ARG_INCLUDE_DIRS)
        cmake_path(ABSOLUTE_PATH dir BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" NORMALIZE)
        list(APPEND include_flags -I "${dir}")
    endforeach ()

    set(build_dir "${CMAKE_CURRENT_BINARY_DIR}/slang/$<CONFIG>")
    set(spv "${build_dir}/${name}.spv")
    set(runtime_dir "$<TARGET_FILE_DIR:${target}>/${ARG_OUTPUT_DIR}")

    add_custom_command(
            OUTPUT "${spv}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${build_dir}"
            COMMAND "${SLANGC_EXECUTABLE}" "${source}"
                    -target spirv
                    -profile ${ARG_PROFILE}
                    -stage ${ARG_STAGE}
                    -entry ${ARG_ENTRY}
                    -fvk-use-entrypoint-name
                    -preserve-params
                    -O0
                    "$<$<CONFIG:Debug>:-g>"
                    ${include_flags}
                    -o "${spv}"
                    -depfile "${spv}.d"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${runtime_dir}"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${spv}" "${runtime_dir}"
            DEPENDS "${source}"
            DEPFILE "${spv}.d"
            COMMENT "Compiling shader ${name}.slang (${ARG_ENTRY})"
            COMMAND_EXPAND_LISTS
            VERBATIM
    )

    set(shader_target "${target}_shader_${name}")
    add_custom_target(${shader_target} DEPENDS "${spv}")
    add_dependencies(${target} ${shader_target})
endfunction()
