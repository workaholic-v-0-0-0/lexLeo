# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_library(
    lexleo_vm_rom
    STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lexleo_vm_rom.c"
)

target_include_directories(
    lexleo_vm_rom
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(
    lexleo_vm_rom
    PUBLIC
        lexleo_hardware_specs
        lexleo_policy_headers
    PRIVATE
        lexleo_assert
)

if (BUILD_TESTING)
    add_subdirectory(tests/unit)
endif ()
