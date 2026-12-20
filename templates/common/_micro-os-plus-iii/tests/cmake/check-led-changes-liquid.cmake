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

# Count the changes of an LED in a QEMU log, written with the
# `-trace led_change_intensity` option, and fail if they are not as expected.
#
# cmake -D LOG_FILE=<path> -D LED_NAME=<name> -D EXPECTED_CHANGES=<number> \
#   -P check-led-changes.cmake

foreach (name LOG_FILE LED_NAME EXPECTED_CHANGES)
  if (NOT DEFINED ${name})
    message (FATAL_ERROR "${name} is not defined")
  endif ()
endforeach ()

if (NOT EXISTS "${LOG_FILE}")
  message (FATAL_ERROR "${LOG_FILE} does not exist; run the test first")
endif ()

file (READ "${LOG_FILE}" log)
string (REGEX MATCHALL "led_change_intensity LED desc:'${LED_NAME}'" changes
              "${log}"
)
list (LENGTH changes count)

if (NOT count EQUAL EXPECTED_CHANGES)
  message (
    FATAL_ERROR
      "${LED_NAME} changed ${count} times, expected ${EXPECTED_CHANGES}"
  )
endif ()

message (STATUS "${LED_NAME} changed ${count} times, as expected")

# -----------------------------------------------------------------------------
