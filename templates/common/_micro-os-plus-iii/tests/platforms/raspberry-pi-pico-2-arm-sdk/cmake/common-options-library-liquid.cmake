# -----------------------------------------------------------------------------
# DO NOT EDIT! Automatically generated from template file:
# {{fromFilePath}}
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

# Add the platform specific compile & link options to the common options
# library. Included after `definitions.cmake`, by `tests-main.cmake`.

# -----------------------------------------------------------------------------

message (
  VERBOSE
  "Including 'tests/platforms/${PLATFORM_NAME}/cmake/common-options-library.cmake'..."
)

# -----------------------------------------------------------------------------

target_compile_definitions (
  micro-os-plus-common-options-interface
  INTERFACE
    # The RTOS configuration is in `cmsis-plus/os-app-config.h`, provided
    # by the platform, or by the tests which need a different one.
    OS_USE_OS_APP_CONFIG_H
    # The trace output, also needed by the RTOS library.
    OS_USE_TRACE_SEMIHOSTING_STDOUT
    $<$<CONFIG:Debug>:TRACE>
    # Full POSIX conformance:
    # https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/V1_chap02.html#tag_02_01_03
    _POSIX_C_SOURCE=200809L
    # For S_IREAD
    _GNU_SOURCE
)

set (
  xpack_platform_common_options
  # The Cortex-M33 cores of the RP2350 have the single precision FPU
  # and the DSP extension.
  -mcpu=cortex-m33
  -mthumb
  -mfloat-abi=hard
  # -fno-move-loop-invariants
  # Embedded builds must be warning free.
  -Werror
  # -flto is not used, for consistency with the other platforms.
  # $<$<CONFIG:Release>:-flto>
  # $<$<CONFIG:MinSizeRel>:-flto>
  $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
  # parameter passing for argument of type
  # 'os::rtos::memory::allocator_stateless_default_resource<os::rtos::thread>'
  # changed in GCC 7.1
  $<$<CXX_COMPILER_ID:GNU>:-Wno-psabi>
  $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>
)

target_compile_options (
  micro-os-plus-common-options-interface
  INTERFACE ${xpack_platform_common_options}
            # The SDK sources are not written for the strict warnings of
            # the tests; all of them are C or assembly, so the warnings are
            # relaxed only for these languages, and the C++ sources of
            # µOS++ IIIe and of the tests keep the full set.
            $<$<COMPILE_LANGUAGE:ASM,C>:-Wno-undef>
            $<$<COMPILE_LANGUAGE:C>:-Wno-c++-compat>
            $<$<COMPILE_LANGUAGE:C>:-Wno-missing-prototypes>
            $<$<COMPILE_LANGUAGE:C>:-Wno-nested-externs>
            $<$<COMPILE_LANGUAGE:C>:-Wno-bad-function-cast>
            # Without `-Wmissing-prototypes`, GCC reports the same C
            # functions with `-Wmissing-declarations` (also in the sources
            # of the CMSIS RTOS validator).
            $<$<COMPILE_LANGUAGE:C>:-Wno-missing-declarations>
            $<$<COMPILE_LANGUAGE:C>:-Wno-padded>
            $<$<COMPILE_LANGUAGE:C>:-Wno-arith-conversion>
)

# When `-flto` is used, the compile options must be passed to the linker too.
target_link_options (
  micro-os-plus-common-options-interface
  INTERFACE
  # -v
  ${xpack_platform_common_options}
  -nostartfiles
  -Wl,--gc-sections
  # The memory map, the sections, and the image definition block are those
  # of the SDK (`pico_standard_link`, which adds `-T memmap_default.ld`,
  # and `pico_crt0`); this script only adds the symbols required by the
  # µOS++ IIIe startup.
  # Prefer absolute paths over paths relative to the build folder.
  -T${CMAKE_SOURCE_DIR}/platforms/raspberry-pi-pico-2-arm-sdk/linker-scripts/micro-os-plus-symbols.ld
)

if ("${CMAKE_C_COMPILER_VERSION}" VERSION_GREATER_EQUAL "12.0.0")
  target_link_options (
    micro-os-plus-common-options-interface INTERFACE
    # .elf has a LOAD segment with RWX permissions (GCC 12)
    -Wl,--no-warn-rwx-segment
  )
endif ()

xpack_display_target_lists (micro-os-plus-common-options-interface)

# -----------------------------------------------------------------------------
