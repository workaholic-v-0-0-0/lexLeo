# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_library(
    osal_env_tests_posix_env
    STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src/osal_env_tests_posix_env.c"
)

target_include_directories(
    osal_env_tests_posix_env
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(
    osal_env_tests_posix_env
    PRIVATE
        lexleo_policy_headers
)
