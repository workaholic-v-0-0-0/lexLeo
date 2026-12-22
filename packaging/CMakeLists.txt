# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

set(CPACK_PACKAGE_NAME "lexleo")
set(CPACK_PACKAGE_VENDOR "Sylvain Labopin")
set(CPACK_PACKAGE_VERSION "0.1.0")
set(CPACK_PACKAGE_CONTACT "Sylvain Labopin")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "LexLeo virtual machine")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_BINARY_DIR}/dist")

if (WIN32)
    include(windows/windows_pack.cmake)
elseif (APPLE)
    include(macos/macos_pack.cmake)
elseif (UNIX)
    include(linux/linux_pack.cmake)
else ()
    message(FATAL_ERROR "Unsupported platform for packaging")
endif ()

install(
    TARGETS lexleo
    RUNTIME DESTINATION bin
)

set(LEXLEO_FIRMWARE_DIR "share/lexleo/rom")
set(
    LEXLEO_ROM_IMAGE
    "${PROJECT_SOURCE_DIR}/resources/rom/rom_image.lexleo_rom_img"
)

install(
    FILES "${LEXLEO_ROM_IMAGE}"
    DESTINATION "${LEXLEO_FIRMWARE_DIR}"
)

configure_file(
    "${LEXLEO_ROM_IMAGE}"
    "${PROJECT_BINARY_DIR}/${LEXLEO_FIRMWARE_DIR}/rom_image.lexleo_rom_img"
    COPYONLY
)

include(CPack)
