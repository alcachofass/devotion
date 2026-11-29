cmake_minimum_required(VERSION 3.16)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In-source builds are not supported. Use: cmake -S . -B cmake-build"
    )
endif()

project(Devotion LANGUAGES NONE)

find_program(DEVOTION_MAKE_EXECUTABLE
    NAMES gmake make mingw32-make
)

if(NOT DEVOTION_MAKE_EXECUTABLE)
    message(FATAL_ERROR
        "GNU Make is required because the gamecode build uses its existing Makefiles. "
        "Install GNU Make and ensure it is available on PATH."
    )
endif()

execute_process(
    COMMAND "${DEVOTION_MAKE_EXECUTABLE}" --version
    RESULT_VARIABLE DEVOTION_MAKE_VERSION_RESULT
    OUTPUT_VARIABLE DEVOTION_MAKE_VERSION
    ERROR_VARIABLE DEVOTION_MAKE_VERSION_ERROR
)

if(NOT DEVOTION_MAKE_VERSION_RESULT EQUAL 0
   OR NOT DEVOTION_MAKE_VERSION MATCHES "GNU Make")
    message(FATAL_ERROR
        "The make executable at '${DEVOTION_MAKE_EXECUTABLE}' is not GNU Make. "
        "Install GNU Make and ensure it is available on PATH. "
        "${DEVOTION_MAKE_VERSION_ERROR}"
    )
endif()

option(DEVOTION_QUIET "Suppress routine output from the Makefile build" OFF)

set(DEVOTION_OUTPUT_DIR "${PROJECT_BINARY_DIR}/artifacts")
set(DEVOTION_GAMECODE_BUILD_DIR "${PROJECT_BINARY_DIR}/gamecode")

set(DEVOTION_MAKE_PATH_ARGS
    "OUTPUT_DIR=${DEVOTION_OUTPUT_DIR}"
    "GAMECODE_BUILD_DIR=${DEVOTION_GAMECODE_BUILD_DIR}"
)

set(DEVOTION_MAKE_QUIET_ARGS)
if(DEVOTION_QUIET)
    list(APPEND DEVOTION_MAKE_QUIET_ARGS QUIET=1)
endif()

function(add_devotion_make_target cmake_target make_target)
    add_custom_target(${cmake_target}
        COMMAND "${DEVOTION_MAKE_EXECUTABLE}"
            -C "${PROJECT_SOURCE_DIR}"
            "${make_target}"
            ${DEVOTION_MAKE_PATH_ARGS}
            ${DEVOTION_MAKE_QUIET_ARGS}
        USES_TERMINAL
        VERBATIM
    )
endfunction()

add_devotion_make_target(devotion-release release)
add_devotion_make_target(devotion-qvm qvm)
add_devotion_make_target(devotion-clean clean)
add_devotion_make_target(devotion-distclean distclean)
add_devotion_make_target(devotion-clean-assets clean_assets)
add_devotion_make_target(devotion-clean-gamecode clean_gamecode)
add_devotion_make_target(devotion-clean-output clean_output)
