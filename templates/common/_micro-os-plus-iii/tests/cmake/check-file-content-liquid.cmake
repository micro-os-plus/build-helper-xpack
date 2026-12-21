# -----------------------------------------------------------------------------
# DO NOT EDIT! Automatically generated from template file:
# {{fromFilePath}}
#
# This file is part of the µOS++ project (https://micro-os-plus.github.io/).
# Copyright (c) 2026 Liviu Ionescu. All rights reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose is hereby granted, under the terms of the MIT license.
#
# If a copy of the license was not distributed with this file, it can be
# obtained from https://opensource.org/licenses/mit.
#
# -----------------------------------------------------------------------------

# Compare a file written by a test, for example the serial output captured by
# the `-serial file:<path>` option of QEMU, with the expected content, and
# fail if they differ. The carriage returns are ignored.
#
# cmake -D ACTUAL_FILE=<path> -D EXPECTED_FILE=<path> \
#   -P check-file-content.cmake

foreach (name ACTUAL_FILE EXPECTED_FILE)
  if (NOT DEFINED ${name})
    message (FATAL_ERROR "${name} is not defined")
  endif ()
  if (NOT EXISTS "${${name}}")
    message (FATAL_ERROR "${${name}} does not exist; run the test first")
  endif ()
endforeach ()

file (READ "${ACTUAL_FILE}" actual)
file (READ "${EXPECTED_FILE}" expected)

string (REPLACE "\r" "" actual "${actual}")
string (REPLACE "\r" "" expected "${expected}")

if (NOT actual STREQUAL expected)
  message (
    FATAL_ERROR
      "${ACTUAL_FILE} differs from ${EXPECTED_FILE}\n"
      "--- actual ---\n${actual}\n--- expected ---\n${expected}"
  )
endif ()

message (STATUS "${ACTUAL_FILE} has the expected content")

# -----------------------------------------------------------------------------
