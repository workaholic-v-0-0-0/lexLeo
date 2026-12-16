# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_library(
    lexleo_app_borrower
    STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src/borrowers/lexleo_app_borrower.c"
)
target_include_directories(
    lexleo_app_borrower
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include/borrowers"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/common"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(
    lexleo_app_borrower
    PRIVATE
        osal_mem
        osal_stdio
        osal_file
        osal_str
        osal_time
        stream_owner # Required for runtime stream creation and destruction.
        logger_borrower
        lexleo_vm_borrower
        lexleo_assert
)

set(
    LOG_PATH_PROVIDER_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/src/cr/platform"
)

set(
    LOG_PATH_PROVIDER_SOURCE
    "$<$<PLATFORM_ID:Windows>:${LOG_PATH_PROVIDER_DIR}/lexleo_app_log_path_win32.c>"
    "$<$<PLATFORM_ID:Darwin>:${LOG_PATH_PROVIDER_DIR}/lexleo_app_log_path_macos.c>"
    "$<$<PLATFORM_ID:Linux,FreeBSD,OpenBSD,SunOS>:${LOG_PATH_PROVIDER_DIR}/lexleo_app_log_path_linux.c>"
)

add_library(
    lexleo_app_cr_opaque
    STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src/cr/lexleo_app_cr.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/cr/lexleo_app_log_path.c"
        ${LOG_PATH_PROVIDER_SOURCE}
)

target_include_directories(
    lexleo_app_cr_opaque
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include/common"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/cr_opaque"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(

    lexleo_app_cr_opaque

    PUBLIC

        lexleo_app_borrower

        lexleo_policy_headers

    PRIVATE

        osal_mem
        osal_stdio
        osal_file
        osal_str
        osal_time
        osal_env

        stream_cr
        stdio_stream_cr
        fs_stream_cr
        dynamic_buffer_stream_cr

        logger_cr
        logger_adapter
        logger_default_cr

        lexleo_vm_cr

        lexleo_assert
        lexleo_panic
)

if (BUILD_TESTING)
    add_subdirectory(tests)
endif ()
