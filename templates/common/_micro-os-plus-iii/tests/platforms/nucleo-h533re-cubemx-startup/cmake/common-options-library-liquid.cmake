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
  # The unit-* debug binaries are large and the flash is only 512K; The
  # workaround is to use the `-Og` option, which is a compromise between `-O0`
  # and `-O1` that reduces the size to about 490K.
  $<$<CONFIG:Debug>:-Og>
  
  # The Cortex-M33 core of the STM32H533 has the single precision FPU and
  # the DSP extension.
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
  # ... libs-c/src/stdlib/exit.c:132:46
  # $<$<CXX_COMPILER_ID:GNU>:-Wno-missing-attributes>
  # parameter passing for argument of type
  # 'os::rtos::memory::allocator_stateless_default_resource<os::rtos::thread>'
  # changed in GCC 7.1
  $<$<CXX_COMPILER_ID:GNU>:-Wno-psabi>
  # $<$<COMPILE_LANGUAGE:C>:-fxxx>
  # https://cmake.org/cmake/help/v3.20/manual/cmake-generator-expressions.7.html?highlight=compile_language#genex:COMPILE_LANGUAGE
  # $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
  # $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
  # $<$<COMPILE_LANGUAGE:CXX>:-fno-use-cxa-atexit>
  $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>
)

target_compile_options (
  micro-os-plus-common-options-interface INTERFACE ${xpack_platform_common_options}
)

# When `-flto` is used, the compile options must be passed to the linker too.
target_link_options (
  micro-os-plus-common-options-interface
  INTERFACE
  # -v
  ${xpack_platform_common_options}
  -nostartfiles
  # --specs=rdimon.specs -Wl,--start-group -lgcc -lc -lc -lm -lrdimon
  # -Wl,--end-group
  # Force the linker to keep the interrupt vectors which otherwise are not
  # referred from anywhere. -u_interrupt_vectors
  # nano has no exceptions. -specs=nano.specs
  -Wl,--gc-sections
)

if ("${CMAKE_C_COMPILER_VERSION}" VERSION_GREATER_EQUAL "12.0.0")
  target_link_options (
    micro-os-plus-common-options-interface INTERFACE
    # .elf has a LOAD segment with RWX permissions (GCC 12)
    -Wl,--no-warn-rwx-segment
  )
endif ()

target_link_options (
  micro-os-plus-common-options-interface
  INTERFACE
  # The linker scripts are in the device folder, but which ones to use is a
  # platform decision. Prefer absolute paths over paths relative to the build
  # folder.
  -T${CMAKE_SOURCE_DIR}/devices/stm32h533re-cubemx-startup/linker-scripts/mem.ld
  -T${CMAKE_SOURCE_DIR}/devices/stm32h533re-cubemx-startup/linker-scripts/sections-flash.ld
)

xpack_display_target_lists (micro-os-plus-common-options-interface)

# -----------------------------------------------------------------------------
