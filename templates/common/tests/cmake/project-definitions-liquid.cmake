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
# Project specific definitions.

set (xpack_dependencies_tests_folders)
{%- if testsConfig.hasFootprintBenchmarks %}
set (XPACK_ENABLE_FOOTPRINT_BENCHMARKS_TEST false)

if (XPACK_ENABLE_FOOTPRINT_BENCHMARKS_TEST)
{% for testName in testsConfig.tests %}
set (XPACK_ENABLE_{{ testName | replace: '-', '_' | upcase }}_TEST false)
{%- endfor %}

# The footprint benchmark programs (`sources/benchmarks/footprint`).
#
# The programs without a third-party framework are always built; those of the
# other frameworks only if `xpm run fetch-benchmarks-frameworks` fetched the
# framework into the `benchmarks-frameworks` folder. The executables are
# defined in the platform `cmake/artefacts.cmake`, which skips those listed
# in `xpack_footprint_benchmarks_not_built`, and does not run those listed in
# `xpack_footprint_benchmarks_not_run`; both lists are set in the platform
# `cmake/definitions.cmake`.

set (xpack_footprint_benchmarks baseline printf micro-test-plus)

# Pairs of benchmark names and the `benchmarks-frameworks` sub-folders they
# require (for snitch, the generated configuration header).
set (
  xpack_footprint_frameworks
  "unity:unity"
  "cpputest:cpputest"
  "doctest:doctest"
  "catch2:catch2"
  "boost-ut:boost-ut"
  "boost-test:boost"
  "googletest:googletest"
  "snitch:snitch-config"
)

foreach (pair ${xpack_footprint_frameworks})
  string (REPLACE ":" ";" pair_list "${pair}")
  list (GET pair_list 0 benchmark_name)
  list (GET pair_list 1 framework_folder)
  if (EXISTS "${CMAKE_SOURCE_DIR}/benchmarks-frameworks/${framework_folder}")
    list (APPEND xpack_footprint_benchmarks "${benchmark_name}")
  else ()
    message (VERBOSE "Footprint benchmark '${benchmark_name}' skipped, "
             "'benchmarks-frameworks/${framework_folder}' not found"
    )
  endif ()
endforeach ()

# The stubs come first, since some of the framework programs depend on them.
list (APPEND xpack_dependencies_tests_folders
      "${CMAKE_SOURCE_DIR}/{% if isMicroOsPlusIII %}xpacks/@micro-os-plus/micro-os-plus-iii-tests-sources/{% endif %}sources/benchmarks/footprint/common"
)
foreach (benchmark_name ${xpack_footprint_benchmarks})
  list (APPEND xpack_dependencies_tests_folders
        "${CMAKE_SOURCE_DIR}/{% if isMicroOsPlusIII %}xpacks/@micro-os-plus/micro-os-plus-iii-tests-sources/{% endif %}sources/benchmarks/footprint/${benchmark_name}"
  )
endforeach ()

else()
{%- endif %}
{% for testName in testsConfig.tests %}
set (XPACK_ENABLE_{{ testName | replace: '-', '_' | upcase }}_TEST true)
{%- endfor %}

# Each test has its own library. Add only those enabled.
{%- for testName in testsConfig.tests %}
if (XPACK_ENABLE_{{ testName | replace: '-', '_' | upcase }}_TEST)
  list (
    APPEND
    xpack_dependencies_tests_folders
    "${CMAKE_SOURCE_DIR}/{% if isMicroOsPlusIII %}xpacks/@micro-os-plus/micro-os-plus-iii-tests-sources/{% endif %}sources/{{ testName }}"
  )
endif ()
{% endfor %}
{%- if testsConfig.hasFootprintBenchmarks %}
endif ()
{%- endif %}
# -----------------------------------------------------------------------------

set (XPACK_ENABLE_REPORT_SIZE true)
set (XPACK_ENABLE_CREATE_HEX false)
set (XPACK_ENABLE_CREATE_LISTING false)

# -----------------------------------------------------------------------------
