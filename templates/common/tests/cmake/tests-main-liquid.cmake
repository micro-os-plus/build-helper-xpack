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

# -----------------------------------------------------------------------------

# Bare-metal executables have the .elf extension.
if (CMAKE_SYSTEM_NAME STREQUAL "Generic")
  set (CMAKE_EXECUTABLE_SUFFIX ".elf")
endif ()

# -----------------------------------------------------------------------------
# Non-target specific definitions.

# The globals must be included in this scope, before creating any targets. The
# compile options, symbols and include folders apply to all compiled sources,
# from all libraries.
if ("${CMAKE_HOST_SYSTEM_NAME}" STREQUAL "Windows")
  set (extension ".cmd")
endif ()

# Define functions like add_cross_test_executable().
include ("cmake/common-functions.cmake")

# Define `micro-os-plus::common-options` with the compile & link options common
# to all platforms.
include ("cmake/common-options-library.cmake")

# -----------------------------------------------------------------------------
# Dependencies.

# Optionally, override the project definitions with platform specific values.
if (EXISTS
    "${CMAKE_SOURCE_DIR}/platforms/${PLATFORM_NAME}/cmake/definitions.cmake"
)
  message (VERBOSE "") # Separator for readability
  include ("platforms/${PLATFORM_NAME}/cmake/definitions.cmake")
endif ()

# Optionally, add the platform specific options to the
# `micro-os-plus::common-options` library.
if (EXISTS
    "${CMAKE_SOURCE_DIR}/platforms/${PLATFORM_NAME}/cmake/common-options-library.cmake"
)
  message (VERBOSE "") # Separator for readability
  include ("platforms/${PLATFORM_NAME}/cmake/common-options-library.cmake")
endif ()

message (VERBOSE "") # Separator for readability
# Set `xpack_dependencies_folders` with the platform specific dependencies.
include ("platforms/${PLATFORM_NAME}/cmake/dependencies-folders.cmake")

# Add the platform itself, as the last folder, after all its dependencies.
list (APPEND xpack_dependencies_folders
      "${CMAKE_SOURCE_DIR}/platforms/${PLATFORM_NAME}"
)

{% if packageScopedName == '@micro-os-plus/diag-trace' -%}
# Add the project library, defined one level above.
message (VERBOSE "") # Separator for readability
message (VERBOSE "Adding top library...")
message (VERBOSE "") # Separator for readability
add_subdirectory (".." "top-bin")

{% endif -%}

foreach (folder ${xpack_dependencies_folders})
  file (RELATIVE_PATH relative_folder "${CMAKE_SOURCE_DIR}" "${folder}")
  message (VERBOSE "  ${relative_folder}")
endforeach ()

# Iterate the dependencies, and the platform, and `add_subdirectory()`.
message (VERBOSE "") # Separator for readability
message (VERBOSE "Adding dependencies and platform libraries...")
xpack_add_dependencies_subdirectories (
  "${xpack_dependencies_folders}" "dependencies-bin"
)

# Optionally, set `xpack_dependencies_libraries` with the platform specific
# libraries.
if (EXISTS
    "${CMAKE_SOURCE_DIR}/platforms/${PLATFORM_NAME}/cmake/dependencies-libraries.cmake"
)
  message (VERBOSE "") # Separator for readability
  include ("platforms/${PLATFORM_NAME}/cmake/dependencies-libraries.cmake")
  foreach (library ${xpack_dependencies_libraries})
    message (VERBOSE "  ${library}")
  endforeach ()
else ()
  set (xpack_dependencies_libraries)
endif ()

# Optionally, define the platform specific aliases of the generic libraries
# (for example `micro-os-plus::architecture`). The aliases can refer only to
# libraries that are already defined, so this must follow both the dependencies
# and the platform library. The platform library can link the aliases, since
# CMake resolves the linked names only after all files are processed.
if (EXISTS
    "${CMAKE_SOURCE_DIR}/platforms/${PLATFORM_NAME}/cmake/libraries-aliases.cmake"
)
  message (VERBOSE "") # Separator for readability
  include ("platforms/${PLATFORM_NAME}/cmake/libraries-aliases.cmake")
endif ()

{% if isMicroOsPlus -%}
# The public interface of the platform: its compile settings, and those of its
# dependencies, without the sources. The libraries which are compiled separately
# from the tests link it, in the platform `artefacts.cmake`; with the platform
# library itself, the sources would be compiled into them too.
add_library (
  micro-os-plus-platform-public-interface INTERFACE EXCLUDE_FROM_ALL
)
target_include_directories (
  micro-os-plus-platform-public-interface
  INTERFACE
    $<TARGET_PROPERTY:micro-os-plus::platform,INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions (
  micro-os-plus-platform-public-interface
  INTERFACE
    $<TARGET_PROPERTY:micro-os-plus::platform,INTERFACE_COMPILE_DEFINITIONS>
)
target_compile_options (
  micro-os-plus-platform-public-interface
  INTERFACE $<TARGET_PROPERTY:micro-os-plus::platform,INTERFACE_COMPILE_OPTIONS>
)

{% endif -%}
{% if topConfig.isSuite != true and packageScopedName != '@micro-os-plus/diag-trace' -%}
# -----------------------------------------------------------------------------

# Add the project library, defined one level above.
message (VERBOSE "") # Separator for readability
message (VERBOSE "Adding top library...")
message (VERBOSE "") # Separator for readability
add_subdirectory (".." "top-bin")

{% endif -%}

# -----------------------------------------------------------------------------

# Iterate the folders from `project-definitions.cmake` and `add_subdirectory()`.
message (VERBOSE "") # Separator for readability
message (VERBOSE "Adding tests libraries...")
xpack_add_dependencies_subdirectories (
  "${xpack_dependencies_tests_folders}" "tests-bin"
)

# -----------------------------------------------------------------------------

# With all libraries processed, include the artefacts and tests definitions.
message (VERBOSE "") # Separator for readability
message (VERBOSE "Adding tests artefacts...")
message (VERBOSE "") # Separator for readability
include ("platforms/${PLATFORM_NAME}/cmake/artefacts.cmake")

# -----------------------------------------------------------------------------

message (VERBOSE "") # Separator for readability

# -----------------------------------------------------------------------------
