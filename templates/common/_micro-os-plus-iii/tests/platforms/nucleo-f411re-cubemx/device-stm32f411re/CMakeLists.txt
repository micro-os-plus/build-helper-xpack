# -----------------------------------------------------------------------------
#
# This file is part of the µOS++ project (https://micro-os-plus.github.io/).
# Copyright (c) 2023-2026 Liviu Ionescu. All rights reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose is hereby granted, under the terms of the MIT license.
#
# If a copy of the license was not distributed with this file, it can be
# obtained from https://opensource.org/licenses/mit.
#
# -----------------------------------------------------------------------------

message (VERBOSE
         "Processing 'tests/platforms/${PLATFORM_NAME}/device-stm32f411re/'..."
)

# -----------------------------------------------------------------------------
# Define the device library.
add_library (
  micro-os-plus-device-stm32f411re-interface INTERFACE EXCLUDE_FROM_ALL
)

# -----------------------------------------------------------------------------
target_include_directories (
  micro-os-plus-device-stm32f411re-interface INTERFACE "include"
)

target_sources (
  micro-os-plus-device-stm32f411re-interface
  INTERFACE "src/exception-handlers.cpp" "src/vectors-stm32f411xe.c"
)

target_compile_definitions (
  micro-os-plus-device-stm32f411re-interface
  INTERFACE MICRO_OS_PLUS_DEVICE_STM32F411RE
)

# Silence the warnings in the STM32CubeMX code, the HAL drivers, and the
# CMSIS headers. These are interface options, so they also apply to the RTOS
# and to the test sources; they will be limited to the CubeMX sources when the
# object libraries of the device package are used.
target_compile_options (
  micro-os-plus-device-stm32f411re-interface INTERFACE -Wno-padded
                                                       -Wno-unused-parameter
)

target_link_options (
  micro-os-plus-device-stm32f411re-interface INTERFACE
  -T${CMAKE_CURRENT_SOURCE_DIR}/linker-scripts/mem.ld
  -T${CMAKE_CURRENT_SOURCE_DIR}/linker-scripts/sections-flash.ld
)

target_link_libraries (
  micro-os-plus-device-stm32f411re-interface
  INTERFACE micro-os-plus::stm32cubemx-application
            micro-os-plus::stm32cubemx-drivers
)

if (COMMAND xpack_display_target_lists)
  xpack_display_target_lists (micro-os-plus-device-stm32f411re-interface)
endif ()

# -----------------------------------------------------------------------------
# Aliases.
add_library (
  micro-os-plus::device-stm32f411re ALIAS
  micro-os-plus-device-stm32f411re-interface
)
message (
  VERBOSE
  "> micro-os-plus::device-stm32f411re -> micro-os-plus-device-stm32f411re-interface"
)

# -----------------------------------------------------------------------------
