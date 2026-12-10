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
         "Processing 'tests/platforms/${PLATFORM_NAME}/device-stm32f767zi/'..."
)

# -----------------------------------------------------------------------------
# Define the device library.
add_library (
  micro-os-plus-device-stm32f767zi-interface INTERFACE EXCLUDE_FROM_ALL
)

# -----------------------------------------------------------------------------
target_include_directories (
  micro-os-plus-device-stm32f767zi-interface INTERFACE "include"
)

target_sources (
  micro-os-plus-device-stm32f767zi-interface
  INTERFACE "src/exception-handlers.cpp" "src/vectors-stm32f767xx.c"
)

target_compile_definitions (
  micro-os-plus-device-stm32f767zi-interface
  INTERFACE MICRO_OS_PLUS_DEVICE_STM32F767ZI
)

# Silence the warnings in the STM32CubeMX code, the HAL drivers, and the
# CMSIS headers. These are interface options, so they also apply to the RTOS
# and to the test sources; they will be limited to the CubeMX sources when the
# object libraries of the device package are used.
target_compile_options (
  micro-os-plus-device-stm32f767zi-interface
  INTERFACE $<$<COMPILE_LANGUAGE:C>:-Wno-bad-function-cast>
            -Wno-conversion
            -Wno-duplicated-branches
            -Wno-padded
            -Wno-redundant-decls
            -Wno-switch-enum
            -Wno-unused-parameter
)

target_link_options (
  micro-os-plus-device-stm32f767zi-interface INTERFACE
  -T${CMAKE_CURRENT_SOURCE_DIR}/linker-scripts/mem.ld
  -T${CMAKE_CURRENT_SOURCE_DIR}/linker-scripts/sections-flash.ld
)

# The CubeMX code is provided by the separate
# `@micro-os-plus/device-stm32f767zit6-cubemx` package.
target_link_libraries (
  micro-os-plus-device-stm32f767zi-interface
  INTERFACE micro-os-plus::stm32cubemx-application
            micro-os-plus::stm32cubemx-drivers
)

if (COMMAND xpack_display_target_lists)
  xpack_display_target_lists (micro-os-plus-device-stm32f767zi-interface)
endif ()

# -----------------------------------------------------------------------------
# Aliases.
add_library (
  micro-os-plus::device-stm32f767zi ALIAS
  micro-os-plus-device-stm32f767zi-interface
)
message (
  VERBOSE
  "> micro-os-plus::device-stm32f767zi -> micro-os-plus-device-stm32f767zi-interface"
)

# -----------------------------------------------------------------------------
