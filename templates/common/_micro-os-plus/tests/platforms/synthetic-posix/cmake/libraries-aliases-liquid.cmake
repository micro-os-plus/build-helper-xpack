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

# The generic architecture library, linked by the platform library.
# An alias cannot refer to another alias, so use the name of the actual library.

# https://cmake.org/cmake/help/v3.20/command/add_library.html#alias-libraries
add_library (
  micro-os-plus::architecture ALIAS
  micro-os-plus-iv-architecture-synthetic-posix-interface
)
message (
  VERBOSE
  "a> micro-os-plus::architecture -> micro-os-plus-iv-architecture-synthetic-posix-interface"
)

# -----------------------------------------------------------------------------
