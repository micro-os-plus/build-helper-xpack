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

# Define a list of libraries dependencies.

# -----------------------------------------------------------------------------

message (
  VERBOSE
  "Including 'tests/platforms/${PLATFORM_NAME}/cmake/dependencies-libraries.cmake'..."
)

# -----------------------------------------------------------------------------

# More libraries in addition to common ones (common-options and platform).
# Included in `cmake/project-functions.cmake`.

# `xpack_dependencies_public_libraries` has the same libraries, but only their
# headers, without the sources, for the targets which must not compile them
# again (see `artefacts.cmake`).

# The option is defined in `definitions.cmake`.
if (XPACK_SYNTHETIC_POSIX_USE_LIBUCONTEXT)
  # The POSIX user context library, linked to all tests.
  # libucontext has a separate library for each architecture: x86 for the
  # x86_64 hosts and arm64 for the AArch64 hosts (GNU/Linux and macOS); the
  # other hosts are not supported.
  if (CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    set (xpack_dependencies_libraries xpack-3rd-party::libucontext-x86)
    set (xpack_dependencies_public_libraries
         xpack-3rd-party-libucontext-x86-public-interface
    )
  elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|ARM64)$")
    set (xpack_dependencies_libraries xpack-3rd-party::libucontext-arm64)
    set (xpack_dependencies_public_libraries
         xpack-3rd-party-libucontext-arm64-public-interface
    )
  else ()
    message (
      FATAL_ERROR
        "libucontext is not available for ${CMAKE_SYSTEM_NAME} on ${CMAKE_SYSTEM_PROCESSOR}"
    )
  endif ()
else ()
  # The default implementation needs no other libraries.
  set (xpack_dependencies_libraries)
  set (xpack_dependencies_public_libraries)
endif ()

# -----------------------------------------------------------------------------
