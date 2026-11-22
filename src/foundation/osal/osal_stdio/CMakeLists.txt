# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

set(
    SRC_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

set(
    OSAL_SRC
    "${SRC_DIR}/osal_stdio.c"
    "$<$<PLATFORM_ID:Windows>:${SRC_DIR}/osal_stdio_win32.c>"
    "$<$<PLATFORM_ID:Darwin>:${SRC_DIR}/osal_stdio_posix.c>"
    "$<$<PLATFORM_ID:Linux,FreeBSD,OpenBSD,SunOS>:${SRC_DIR}/osal_stdio_posix.c>"
)

add_library(
    osal_stdio
    STATIC
        ${OSAL_SRC}
)

target_include_directories(
    osal_stdio
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(
    osal_stdio
    PUBLIC
        lexleo_policy_headers
    PRIVATE
        lexleo_panic
)

add_library(
    osal_stdio_api
    INTERFACE
)

target_include_directories(
    osal_stdio_api
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(
    osal_stdio_api
    INTERFACE
        lexleo_policy_headers
)

if (BUILD_TESTING)
    add_subdirectory(tests)
endif ()
