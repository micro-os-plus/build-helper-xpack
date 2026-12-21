# -----------------------------------------------------------------------------
#
# This file is part of the µOS++ project (https://micro-os-plus.github.io/).
# Copyright (c) 2022-{{currentYear}} Liviu Ionescu. All rights reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose is hereby granted, under the terms of the MIT license.
#
# If a copy of the license was not distributed with this file, it can be
# obtained from https://opensource.org/licenses/mit.
#
# -----------------------------------------------------------------------------

# Platform specific definitions.

# -----------------------------------------------------------------------------

message (
  VERBOSE
  "Including 'tests/platforms/${PLATFORM_NAME}/cmake/definitions.cmake'..."
)

# -----------------------------------------------------------------------------

# Used by the platform library (`CMakeLists.txt`), to select the device and
# the linker scripts of `@micro-os-plus/micro-os-plus-iii-devices-qemu-cortexm`.
set (xpack_device_compile_definition "MICRO_OS_PLUS_DEVICE_QEMU_CORTEX_M33")

set (
  xpack_device_linker_scripts_folder
  "${CMAKE_SOURCE_DIR}/xpacks/@micro-os-plus/micro-os-plus-iii-devices-qemu-cortexm/linker-scripts"
)

set (xpack_device_linker_script_file_name "mem-mps2-an505.ld")

# -----------------------------------------------------------------------------

# Create the listing files.
# set (XPACK_ENABLE_CREATE_LISTING true)

# -----------------------------------------------------------------------------

# Disabled by default, since QEMU does not display the LED.
option (XPACK_ENABLE_BLINKY_TEST "Build and run the blinky test" OFF)

if (XPACK_ENABLE_BLINKY_TEST)
  list (
    APPEND
    xpack_dependencies_tests_folders
    "${CMAKE_SOURCE_DIR}/xpacks/@micro-os-plus/micro-os-plus-iii-tests-sources/sources/blinky"
  )
endif ()

# -----------------------------------------------------------------------------
