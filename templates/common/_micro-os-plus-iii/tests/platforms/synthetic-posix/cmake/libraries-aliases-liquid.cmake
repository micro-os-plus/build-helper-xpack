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

# Define the platform specific aliases of the generic libraries. Included by
# `tests-main.cmake`, after the dependencies and the platform library are added.

# -----------------------------------------------------------------------------

message (
  VERBOSE
  "Including 'tests/platforms/${PLATFORM_NAME}/cmake/libraries-aliases.cmake'..."
)

# -----------------------------------------------------------------------------

# Select the implementation of the port; the option is defined in
# `definitions.cmake`.
if (XPACK_SYNTHETIC_POSIX_USE_LIBUCONTEXT)
  set (xpack_architecture_library_name
       "micro-os-plus-iii-architecture-synthetic-posix-libucontext"
  )
else ()
  set (xpack_architecture_library_name
       "micro-os-plus-iii-architecture-synthetic-posix"
  )
endif ()

# An alias cannot refer to another alias, so use the names of the actual
# libraries.
# https://cmake.org/cmake/help/v3.20/command/add_library.html#alias-libraries
add_library (
  micro-os-plus::architecture ALIAS
  ${xpack_architecture_library_name}-interface
)
message (
  VERBOSE
  "a> micro-os-plus::architecture -> ${xpack_architecture_library_name}-interface"
)

# This alias is for the `CMakeLists.txt` files generated from xcdl, which
# link both `<name>` and `<name>-public-interface` for each dependency.
add_library (
  micro-os-plus-architecture-public-interface ALIAS
  ${xpack_architecture_library_name}-public-interface
)
message (
  VERBOSE
  "a> micro-os-plus-architecture-public-interface -> ${xpack_architecture_library_name}-public-interface"
)

# The tests link the platform only by its generic name.
add_library (
  micro-os-plus::platform ALIAS
  micro-os-plus-iii-platform-synthetic-posix-interface
)
message (
  VERBOSE
  "a> micro-os-plus::platform -> micro-os-plus-iii-platform-synthetic-posix-interface"
)

# The same platform, with the sources of the architecture and, if used, of
# `libucontext`, compiled only once, with the common
# `cmsis-plus/os-app-config.h`. The tests which have their own configuration
# must link `micro-os-plus::platform`.
add_library (
  micro-os-plus::platform-objects-library ALIAS
  micro-os-plus-iii-platform-synthetic-posix-objects-library
)
message (
  VERBOSE
  "a> micro-os-plus::platform-objects-library -> micro-os-plus-iii-platform-synthetic-posix-objects-library"
)

# -----------------------------------------------------------------------------
