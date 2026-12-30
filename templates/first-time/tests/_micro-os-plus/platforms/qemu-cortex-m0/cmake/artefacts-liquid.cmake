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

# Currently QEMU does not support any M0 board. The mps2-an385 board has a
# Cortex-M3 CPU, but it is the closest to M0, and it is used for testing the M0
# code.
set (XPACK_QEMU_BINARY "qemu-system-arm")
set (XPACK_QEMU_MACHINE_ARGS --machine mps2-an385 --cpu cortex-m3)
set (XPACK_QEMU_EXTRA_ARGS --nographic -d unimp,guest_errors,cpu_reset)

# These libraries are compiled separately from the tests, and need the same
# compile options: the common ones, and those of the platform.
{%- if testsConfig.useObjectsLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-objects-library
)
target_link_libraries (
  {{ packageScope }}-{{ packageName }}-objects-library
  PRIVATE micro-os-plus-platform-public-interface
)
{%- elsif testsConfig.useStaticLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-static-library
)
target_link_libraries (
  {{ packageScope }}-{{ packageName }}-static-library
  PRIVATE micro-os-plus-platform-public-interface
)
{% endif %}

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

if (XPACK_ENABLE_UNIT_TEST)
  add_cross_test_executable (unit-test)
  target_link_cross_tests_libraries (unit-test tests::unit)

  xpack_display_target_lists (unit-test)
  message (VERBOSE "A> unit-test")

  add_qemu_test (
    NAME "unit-test" COMMAND unit-test one two)

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------
