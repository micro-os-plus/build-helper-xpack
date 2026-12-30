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

# This file defines project specific functions used by the platforms.

# -----------------------------------------------------------------------------

message (VERBOSE "Including 'tests/cmake/project-functions.cmake'...")

# -----------------------------------------------------------------------------

# `xpack_dependencies_libraries` is defined in the optional platform
# `cmake/dependencies-libraries.cmake` file; without it, the list is empty.
#
# The platform and these dependencies are linked as sources, compiled for each
# test, unless the caller passes `micro-os-plus::platform-objects-library` in
# the list of libraries, on the platforms which define it. The tests with their
# own `cmsis-plus/os-app-config.h` must use the sources.

function (target_link_native_test_libraries name)
  # Bring the device & architecture too.
  set (platform_library micro-os-plus::platform)
  set (dependencies_libraries ${xpack_dependencies_libraries})
  if ("micro-os-plus::platform-objects-library" IN_LIST ARGN)
    # Already in the list, and it has the same content, including the
    # dependencies.
    set (platform_library)
    set (dependencies_libraries)
  endif ()

  target_link_libraries (
    ${name}
    PRIVATE # The compile & link options common to all platforms.
            micro-os-plus::common-options
            #
            # Library with the current test.
            ${ARGN}
            ${dependencies_libraries}
{%- if isMicroOsPlus %}
            # TODO: remove it after updating architecture dependencies.
            micro-os-plus::diag-trace
{%- endif %}
            #
            # Platform dependency.
            ${platform_library}
  )

  if (NOT ARGN)
    message (
      FATAL_ERROR
        "target_link_native_test_libraries: at least one library required"
    )
  endif ()
endfunction ()

# -----------------------------------------------------------------------------

# `xpack_dependencies_libraries` is defined in the optional platform
# `cmake/dependencies-libraries.cmake` file; without it, the list is empty.

function (target_link_cross_tests_libraries name)
  # Bring the device & architecture too.
  set (platform_library micro-os-plus::platform)
  set (dependencies_libraries ${xpack_dependencies_libraries})
  if ("micro-os-plus::platform-objects-library" IN_LIST ARGN)
    # Already in the list, and it has the same content, including the
    # dependencies.
    set (platform_library)
    set (dependencies_libraries)
  endif ()

  target_link_libraries (
    ${name}
    PRIVATE # The compile & link options common to all platforms.
            micro-os-plus::common-options
            #
            # Library with the current test.
            ${ARGN}
            ${dependencies_libraries}
{%- if isMicroOsPlus %}
            # TODO: remove it after updating architecture dependencies.
            micro-os-plus::diag-trace
{%- endif %}
            #
            # Platform specific dependencies.
            ${platform_library}
{%- if isMicroOsPlus %}
            micro-os-plus::semihosting
{%- endif %}
  )

  if (NOT ARGN)
    message (
      FATAL_ERROR
        "target_link_cross_tests_libraries: at least one library required"
    )
  endif ()
endfunction ()

# -----------------------------------------------------------------------------
