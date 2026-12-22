# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_library(
    lexleo_hardware_specs
    INTERFACE
)
target_include_directories(
    lexleo_hardware_specs
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_subdirectory(ram)
add_subdirectory(rom)
