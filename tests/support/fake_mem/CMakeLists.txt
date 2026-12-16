# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_library(
    fake_mem
    STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src/fake_mem.c"
)

target_include_directories(
    fake_mem
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    fake_mem
    PRIVATE
        osal_mem
        osal_str
        lexleo_policy_headers
)
