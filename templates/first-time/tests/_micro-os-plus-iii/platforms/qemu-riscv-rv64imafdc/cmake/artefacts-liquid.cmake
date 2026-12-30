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

# Create the platform specific test executables.

# -----------------------------------------------------------------------------

message (VERBOSE
         "Including 'tests/platforms/${PLATFORM_NAME}/cmake/artefacts.cmake'..."
)

# -----------------------------------------------------------------------------

# NOTE: Exceptions are disabled.

# -----------------------------------------------------------------------------

set (XPACK_QEMU_BINARY "qemu-system-riscv64")
set (XPACK_QEMU_MACHINE_ARGS --machine virt --cpu rv64)
set (
  XPACK_QEMU_EXTRA_ARGS
  -smp
  2
  -bios
  none
  --nographic
  -d
  unimp,guest_errors
)

# These libraries are compiled separately from the tests, and need the same
# compile options: the common ones, and those of the platform.
{%- if testsConfig.useObjectsLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-objects-library
)
target_link_libraries (
  {{ packageScope }}-{{ packageName }}-objects-library
  PRIVATE micro-os-plus-iii-platform-qemu-riscv-rv64imafdc-public-interface
)
{%- elsif testsConfig.useStaticLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-static-library
)
target_link_libraries (
  {{ packageScope }}-{{ packageName }}-static-library
  PRIVATE micro-os-plus-iii-platform-qemu-riscv-rv64imafdc-public-interface
)
{% endif %}

# -----------------------------------------------------------------------------

# These libraries are compiled separately from the tests, and need the same
# compile options: the common ones, and those of the platform.
prepend_compile_common_private_options (
  micro-os-plus-micro-test-plus-static-library
)
target_link_libraries (
  micro-os-plus-micro-test-plus-static-library
  PRIVATE micro-os-plus-iii-platform-qemu-riscv-rv64imafdc-public-interface
)

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_SAMPLE_TEST)
  add_cross_test_executable (sample-test)
  target_link_cross_tests_libraries (sample-test tests::sample)

  xpack_display_target_lists (sample-test)
  message (VERBOSE "A> sample-test")

  add_qemu_test (NAME "sample-test" COMMAND sample-test one two)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_CPP_API_TEST)
  add_cross_test_executable (unit-cpp-api-test)
  target_link_cross_tests_libraries (unit-cpp-api-test test::unit-cpp-api)

  target_compile_definitions (
    unit-cpp-api-test PRIVATE OS_USE_TRACE_SEMIHOSTING_STDOUT
  )

  xpack_display_target_lists (unit-cpp-api-test)
  message (VERBOSE "A> unit-cpp-api-test")

  add_qemu_test (NAME "unit-cpp-api-test" COMMAND unit-cpp-api-test)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_C_API_TEST)
  add_cross_test_executable (unit-c-api-test)
  target_link_cross_tests_libraries (unit-c-api-test test::unit-c-api)

  target_compile_definitions (
    unit-c-api-test PRIVATE OS_USE_TRACE_SEMIHOSTING_STDOUT
  )

  xpack_display_target_lists (unit-c-api-test)
  message (VERBOSE "A> unit-c-api-test")

  add_qemu_test (NAME "unit-c-api-test" COMMAND unit-c-api-test)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_POSIX_IO_TEST)
  add_cross_test_executable (unit-posix-io-test)
  target_link_cross_tests_libraries (unit-posix-io-test test::unit-posix-io)

  target_compile_definitions (
    unit-posix-io-test PRIVATE OS_USE_TRACE_SEMIHOSTING_STDOUT
  )

  xpack_display_target_lists (unit-posix-io-test)
  message (VERBOSE "A> unit-posix-io-test")

  add_qemu_test (NAME "unit-posix-io-test" COMMAND unit-posix-io-test)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_POSIX_LAYER_TEST)
  add_cross_test_executable (unit-posix-layer-test)
  target_link_cross_tests_libraries (
    unit-posix-layer-test test::unit-posix-layer
  )

  # The headers with the standard names, which the toolchain does not have.
  target_link_libraries (
    unit-posix-layer-test PRIVATE micro-os-plus::iii-rtos-posix-layer-standard
  )

  target_compile_definitions (
    unit-posix-layer-test PRIVATE OS_USE_TRACE_SEMIHOSTING_STDOUT
  )

  xpack_display_target_lists (unit-posix-layer-test)
  message (VERBOSE "A> unit-posix-layer-test")

  add_qemu_test (NAME "unit-posix-layer-test" COMMAND unit-posix-layer-test)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------
