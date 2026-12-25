# -----------------------------------------------------------------------------
#
# This file is part of the µOS++ project (https://{{ packageScope }}.github.io/).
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

if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID STREQUAL
                                          "AppleClang"
)
  # Enable it temporarily to check the coverage on macOS.
  set (XPACK_ENABLE_COVERAGE false)
endif ()

# The libraries are compiled before the platform library, so they need to get
# the same compile options.
{%- if testsConfig.useObjectsLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-objects-library
)

# The libraries are compiled before the platform library, so they need to get
# the same compile options.
prepend_compile_common_private_options (
  micro-os-plus-micro-test-plus-static-library
)

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_COVERAGE)
  add_compile_coverage_private_options (
    {{ packageScope }}-{{ packageName }}-objects-library
  )
endif ()
{%- elsif testsConfig.useStaticLibrary %}
prepend_compile_common_private_options (
  {{ packageScope }}-{{ packageName }}-static-library
)

if (XPACK_ENABLE_COVERAGE)
  add_compile_coverage_private_options (
    {{ packageScope }}-{{ packageName }}-static-library
  )
endif ()
{% endif %}

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_SAMPLE_TEST)
  add_native_test_executable (sample-test)
  target_link_native_test_libraries (sample-test tests::sample)

  xpack_display_target_lists (sample-test)
  message (VERBOSE "A> sample-test")

  add_test (NAME "sample-test" COMMAND sample-test one two)
  message (VERBOSE "T> sample-test")

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_CPP_API_TEST)
  add_native_test_executable (unit-cpp-api-test)
  target_link_native_test_libraries (unit-cpp-api-test test::unit-cpp-api)

  target_compile_definitions (
    unit-cpp-api-test
    PRIVATE # Use buffered write with caution, it occasionally hangs.
            # OS_USE_TRACE_POSIX_FWRITE_STDOUT
            OS_USE_TRACE_POSIX_STDOUT
  )

  xpack_display_target_lists (unit-cpp-api-test)
  message (VERBOSE "A> unit-cpp-api-test")

  add_test (NAME "unit-cpp-api-test" COMMAND unit-cpp-api-test)
  message (VERBOSE "T> unit-cpp-api-test")

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_C_API_TEST)
  add_native_test_executable (unit-c-api-test)
  target_link_native_test_libraries (unit-c-api-test test::unit-c-api)

  target_compile_definitions (
    unit-c-api-test
    PRIVATE # Use buffered write with caution, it occasionally hangs.
            # OS_USE_TRACE_POSIX_FWRITE_STDOUT
            OS_USE_TRACE_POSIX_STDOUT
  )

  xpack_display_target_lists (unit-c-api-test)
  message (VERBOSE "A> unit-c-api-test")

  add_test (NAME "unit-c-api-test" COMMAND unit-c-api-test)
  message (VERBOSE "T> unit-c-api-test")

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_POSIX_IO_TEST)
  add_native_test_executable (unit-posix-io-test)
  target_link_native_test_libraries (unit-posix-io-test test::unit-posix-io)

  target_compile_definitions (
    unit-posix-io-test
    PRIVATE # Use buffered write with caution, it occasionally hangs.
            # OS_USE_TRACE_POSIX_FWRITE_STDOUT
            OS_USE_TRACE_POSIX_STDOUT
  )

  xpack_display_target_lists (unit-posix-io-test)
  message (VERBOSE "A> unit-posix-io-test")

  add_test (NAME "unit-posix-io-test" COMMAND unit-posix-io-test)
  message (VERBOSE "T> unit-posix-io-test")

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------

if (XPACK_ENABLE_UNIT_POSIX_LAYER_TEST)
  add_native_test_executable (unit-posix-layer-test)
  target_link_native_test_libraries (unit-posix-layer-test test::unit-posix-layer)

  target_compile_definitions (
    unit-posix-layer-test
    PRIVATE # Use buffered write with caution, it occasionally hangs.
            # OS_USE_TRACE_POSIX_FWRITE_STDOUT
            OS_USE_TRACE_POSIX_STDOUT
  )

  xpack_display_target_lists (unit-posix-layer-test)
  message (VERBOSE "A> unit-posix-layer-test")

  add_test (NAME "unit-posix-layer-test" COMMAND unit-posix-layer-test)
  message (VERBOSE "T> unit-posix-layer-test")

  message (VERBOSE "") # Separator for readability
endif ()

# -----------------------------------------------------------------------------
