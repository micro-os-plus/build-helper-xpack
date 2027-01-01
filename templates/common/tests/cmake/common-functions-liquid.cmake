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

# This file defines common functions used by the platforms.

# -----------------------------------------------------------------------------

message (VERBOSE "Including 'tests/cmake/common-functions.cmake'...")

# -----------------------------------------------------------------------------

if (NOT CMAKE_SIZE)
  set (CMAKE_SIZE "size")
endif ()

if (NOT CMAKE_OBJDUMP)
  set (CMAKE_OBJDUMP "objdump")
endif ()

# -----------------------------------------------------------------------------

function (add_native_test_executable name)
  add_executable (${name})

  set_target_properties (${name} PROPERTIES OUTPUT_NAME "${name}")

{%- if packageScopedName == '@micro-os-plus/diag-trace' %}

  if (NOT name STREQUAL "null-test")
    target_compile_definitions (${name} PUBLIC "MICRO_OS_PLUS_DIAG_TRACE_ENABLED")
  endif ()
{%- endif %}

  # https://cmake.org/cmake/help/v3.20/manual/cmake-generator-expressions.7.html
  # The other link options are defined by the common options and the platform.
  target_link_options (
    ${name} PRIVATE $<$<PLATFORM_ID:Linux,Windows>:-Wl,-Map,${name}-map.txt>
  )

  # TODO use add_custom_target()
  # https://cmake.org/cmake/help/v3.20/command/add_custom_command.html
  if (XPACK_ENABLE_REPORT_SIZE)
    add_custom_command (
      TARGET ${name}
      POST_BUILD
      COMMAND ${CMAKE_SIZE} "$<TARGET_FILE:${name}>"
    )
  endif ()

  if (XPACK_ENABLE_CREATE_LISTING)
    add_custom_command (
      TARGET ${name}
      POST_BUILD
      # --all-headers -> Invalid/Unsupported object file format
      COMMAND ${CMAKE_OBJDUMP} --source --demangle --line-numbers --wide
              "$<TARGET_FILE:${name}>" > ${name}-list.txt
      VERBATIM
    )

    set_property (
      TARGET ${name}
      APPEND
      PROPERTY ADDITIONAL_CLEAN_FILES "${name}-list.txt"
    )
  endif ()
endfunction ()

# -----------------------------------------------------------------------------

function (add_cross_test_executable name)
  add_executable (${name})

  set_target_properties (${name} PROPERTIES OUTPUT_NAME "${name}")
{%- if packageScopedName == '@micro-os-plus/diag-trace' %}

  if (NOT name STREQUAL "null-test")
    target_compile_definitions (${name} PUBLIC "MICRO_OS_PLUS_DIAG_TRACE_ENABLED")
  endif ()
{%- endif %}

  target_link_options (${name} PRIVATE -Wl,-Map,${name}-map.txt # -v
  )

  set_property (
    TARGET ${name}
    APPEND
    PROPERTY ADDITIONAL_CLEAN_FILES "${name}-map.txt"
  )

  # TODO use add_custom_target()
  # https://cmake.org/cmake/help/v3.20/command/add_custom_command.html
  if (XPACK_ENABLE_REPORT_SIZE)
    add_custom_command (
      TARGET ${name}
      POST_BUILD
      COMMAND ${CMAKE_SIZE} --format=berkeley "$<TARGET_FILE:${name}>"
    )
  endif ()

  if (XPACK_ENABLE_CREATE_HEX)
    add_custom_command (
      TARGET ${name}
      POST_BUILD
      COMMAND ${CMAKE_OBJCOPY} -O ihex "$<TARGET_FILE:${name}>"
              "$<TARGET_FILE:${name}>.hex"
    )

    set_property (
      TARGET ${name}
      APPEND
      PROPERTY ADDITIONAL_CLEAN_FILES "$<TARGET_FILE:${name}>.hex"
    )
  endif ()

  if (XPACK_ENABLE_CREATE_LISTING)
    add_custom_command (
      TARGET ${name}
      POST_BUILD
      COMMAND ${CMAKE_OBJDUMP} --source --all-headers --demangle --line-numbers
              --wide "$<TARGET_FILE:${name}>" > ${name}-list.txt
      VERBATIM
    )

    set_property (
      TARGET ${name}
      APPEND
      PROPERTY ADDITIONAL_CLEAN_FILES "${name}-list.txt"
    )
  endif ()
endfunction ()

# -----------------------------------------------------------------------------

function (add_compile_coverage_private_options target)
  target_compile_options (
    ${target}
    PRIVATE $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fprofile-instr-generate
            -fcoverage-mapping -fcoverage-mcdc>
  )
endfunction ()

function (add_link_coverage_private_options target)
  target_link_options (
    ${target} PRIVATE
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fprofile-instr-generate>
  )
endfunction ()

# -----------------------------------------------------------------------------

# prepend_compile_common_private_options(<target>...)
#
# Compile each <target> (an objects or a static library, compiled separately
# from the tests) with the common options, placed before those of the target,
# so that the target can override them. The settings of the platform are not
# included; a target which needs them must link the public interface of the
# platform.

function (prepend_compile_common_private_options)
  if (NOT ARGN)
    message (
      FATAL_ERROR
        "prepend_compile_common_private_options: at least one target required"
    )
  endif ()

  foreach (target IN LISTS ARGN)
    # Preserve whatever is already on the target's INCLUDE_DIRECTORIES so it can
    # be re-appended after common-options instead of staying in front.
    get_target_property (
      existing_include_directories ${target} INCLUDE_DIRECTORIES
    )
    if (existing_include_directories STREQUAL
        "existing_include_directories-NOTFOUND"
    )
      set (existing_include_directories "")
    endif ()

    set_target_properties (${target} PROPERTIES INCLUDE_DIRECTORIES "")

    target_include_directories (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:micro-os-plus::common-options,INTERFACE_INCLUDE_DIRECTORIES>
    )

    if (existing_include_directories)
      target_include_directories (
        ${target} PRIVATE ${existing_include_directories}
      )
    endif ()

    # Preserve whatever is already on the target's COMPILE_DEFINITIONS so it can
    # be re-appended after common-options instead of staying in front.
    get_target_property (
      existing_compile_definitions ${target} COMPILE_DEFINITIONS
    )
    if (existing_compile_definitions STREQUAL
        "existing_compile_definitions-NOTFOUND"
    )
      set (existing_compile_definitions "")
    endif ()

    set_target_properties (${target} PROPERTIES COMPILE_DEFINITIONS "")

    target_compile_definitions (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:micro-os-plus::common-options,INTERFACE_COMPILE_DEFINITIONS>
    )

    if (existing_compile_definitions)
      target_compile_definitions (
        ${target} PRIVATE ${existing_compile_definitions}
      )
    endif ()

    # Preserve whatever is already on the target's COMPILE_OPTIONS so it can be
    # re-appended after common-options instead of staying in front.
    get_target_property (existing_compile_options ${target} COMPILE_OPTIONS)
    if (existing_compile_options STREQUAL "existing_compile_options-NOTFOUND")
      set (existing_compile_options "")
    endif ()

    set_target_properties (${target} PROPERTIES COMPILE_OPTIONS "")

    target_compile_options (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:micro-os-plus::common-options,INTERFACE_COMPILE_OPTIONS>
    )

    if (existing_compile_options)
      target_compile_options (${target} PRIVATE ${existing_compile_options})
    endif ()
  endforeach ()
endfunction ()

# xpack_prepend_common_compile_options(<target> PRIVATE <commons>...)
function (xpack_prepend_common_compile_options target delimiter)
  if (NOT delimiter STREQUAL "PRIVATE")
    message (
      FATAL_ERROR
        "xpack_prepend_common_compile_options: expected PRIVATE after the target, "
        "not '${delimiter}'"
    )
  endif ()

  if (NOT ARGN)
    message (
      FATAL_ERROR
        "xpack_prepend_common_compile_options: at least one common library required"
    )
  endif ()

  # Preserve whatever is already on the target's INCLUDE_DIRECTORIES so it can
  # be re-appended after common-options instead of staying in front.
  get_target_property (
    existing_include_directories ${target} INCLUDE_DIRECTORIES
  )
  if (existing_include_directories STREQUAL
      "existing_include_directories-NOTFOUND"
  )
    set (existing_include_directories "")
  endif ()

  set_target_properties (${target} PROPERTIES INCLUDE_DIRECTORIES "")

  foreach (common IN LISTS ARGN)
    target_include_directories (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:${common},INTERFACE_INCLUDE_DIRECTORIES>
    )
  endforeach ()

  if (existing_include_directories)
    target_include_directories (
      ${target} PRIVATE ${existing_include_directories}
    )
  endif ()

  # Preserve whatever is already on the target's COMPILE_DEFINITIONS so it can
  # be re-appended after common-options instead of staying in front.
  get_target_property (
    existing_compile_definitions ${target} COMPILE_DEFINITIONS
  )
  if (existing_compile_definitions STREQUAL
      "existing_compile_definitions-NOTFOUND"
  )
    set (existing_compile_definitions "")
  endif ()

  set_target_properties (${target} PROPERTIES COMPILE_DEFINITIONS "")

  foreach (common IN LISTS ARGN)
    target_compile_definitions (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:${common},INTERFACE_COMPILE_DEFINITIONS>
    )
  endforeach ()

  if (existing_compile_definitions)
    target_compile_definitions (
      ${target} PRIVATE ${existing_compile_definitions}
    )
  endif ()

  # Preserve whatever is already on the target's COMPILE_OPTIONS so it can be
  # re-appended after common-options instead of staying in front.
  get_target_property (existing_compile_options ${target} COMPILE_OPTIONS)
  if (existing_compile_options STREQUAL "existing_compile_options-NOTFOUND")
    set (existing_compile_options "")
  endif ()

  set_target_properties (${target} PROPERTIES COMPILE_OPTIONS "")

  foreach (common IN LISTS ARGN)
    target_compile_options (
      ${target}
      PRIVATE
        $<TARGET_PROPERTY:${common},INTERFACE_COMPILE_OPTIONS>
    )
  endforeach ()

  if (existing_compile_options)
    target_compile_options (${target} PRIVATE ${existing_compile_options})
  endif ()

endfunction()

# -----------------------------------------------------------------------------

# add_compare_files_test(NAME <compare-name> DEPENDS <depends-name> FILES
# <output-file> <reference-file>)
#
# Registers a compare test named <compare-name>. The test runs compare-files.sh
# to verify <output-file> against <reference-file>. The compare test depends on
# <depends-name>.

function (add_compare_files_test)

  cmake_parse_arguments (PARSE_ARGV 0 arg "" "NAME;DEPENDS" "FILES")

  list (GET arg_FILES 0 output_file)
  list (GET arg_FILES 1 reference_file)

  add_test (NAME "${arg_NAME}"
            COMMAND bash "${CMAKE_SOURCE_DIR}/scripts/compare-files.sh"
                    "${output_file}" "${reference_file}"
  )

  set_tests_properties ("${arg_NAME}" PROPERTIES DEPENDS "${arg_DEPENDS}")

  message (VERBOSE "T> ${arg_NAME}")

endfunction ()

# -----------------------------------------------------------------------------

# add_qemu_test(NAME <test-name> COMMAND <elf-name> [argv[1] argv[2] ...])
#
# Registers a QEMU run test.
#
# <elf-name> is the base name of the ELF file (without the .elf extension) and
# becomes argv[0] in the semihosting configuration. The remaining arguments are
# passed as argv[1], argv[2], etc.

function (add_qemu_test)

  cmake_parse_arguments (PARSE_ARGV 0 arg "" "NAME" "COMMAND")

  # First element is the ELF base name (argv[0] in the semihosting config).
  list (GET arg_COMMAND 0 elf_name)

  # Build the --semihosting-config value from the full argument list.
  set (semihosting_config "enable=on,target=native")
  foreach (a IN LISTS arg_COMMAND)
    string (APPEND semihosting_config ",arg=${a}")
  endforeach ()

  add_test (
    NAME "${arg_NAME}"
    COMMAND
      ${XPACK_QEMU_BINARY}${extension} ${XPACK_QEMU_MACHINE_ARGS} --kernel
      "${elf_name}.elf" ${XPACK_QEMU_EXTRA_ARGS} --semihosting-config
      "${semihosting_config}" -D ${arg_NAME}-qemu.log
  )

  message (VERBOSE "T> ${arg_NAME}")

endfunction ()

# -----------------------------------------------------------------------------

# add_openocd_test(NAME <test-name> COMMAND <elf-name> [argv[1] argv[2] ...])
#
# Registers a test that programs the ELF into a physical board via OpenOCD,
# and runs it with semihosting.
#
# <elf-name> is the base name of the ELF file (without the .elf extension) and
# becomes argv[0] in the semihosting configuration. The remaining arguments are
# passed as argv[1], argv[2], etc.
#
# The platform defines, before the calls:
#
# - XPACK_OPENOCD_BINARY: the OpenOCD executable (default `openocd`);
# - XPACK_OPENOCD_ARGS: the arguments that disable the ports and select the
#   probe and the target (`-s`, `-f`, and `-c` options);
# - XPACK_OPENOCD_RUN_COMMANDS: optional OpenOCD commands, executed after the
#   programming and before the semihosting setup (for example to select the
#   core of a dual-core device);
# - XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS: the delay between consecutive
#   OpenOCD tests (default 2; 0 disables it).
#
# The program is started with `reset halt` and `resume`, not with `reset`: an
# early semihosting call may halt the core while OpenOCD is still in the reset
# procedure, and remain unserviced.
#
# Back-to-back OpenOCD sessions were observed to fail intermittently in the
# "verify" step, with USB communication errors ("error reading USB data",
# "Pipe error", "CMSIS-DAP command SWD_Sequence failed"), most likely because
# the USB stack of the probe or of the host had not yet settled after the
# previous session released the device. Thus a settle delay test is inserted
# between consecutive OpenOCD tests, and the dependencies are chained, so that
# ctest runs them strictly in order: previous test, delay, this test.

function (add_openocd_test)

  cmake_parse_arguments (PARSE_ARGV 0 arg "" "NAME" "COMMAND")

  # First element is the ELF base name (argv[0] in the semihosting config).
  list (GET arg_COMMAND 0 elf_name)

  set (semihosting_cmdline "arm semihosting_cmdline")
  foreach (a IN LISTS arg_COMMAND)
    string (APPEND semihosting_cmdline " ${a}")
  endforeach ()

  if (DEFINED XPACK_OPENOCD_BINARY)
    set (openocd_binary "${XPACK_OPENOCD_BINARY}")
  else ()
    set (openocd_binary "openocd")
  endif ()

  if (DEFINED XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS)
    set (settle_delay "${XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS}")
  else ()
    set (settle_delay "2")
  endif ()

  set (run_args "")
  foreach (c IN LISTS XPACK_OPENOCD_RUN_COMMANDS)
    list (APPEND run_args -c "${c}")
  endforeach ()

  set (openocd_depends "")
  if (DEFINED XPACK_LAST_OPENOCD_TEST_NAME)
    if (settle_delay GREATER 0)
      set (settle_test_name "${arg_NAME}-usb-settle-delay")
      add_test (NAME "${settle_test_name}" COMMAND "${CMAKE_COMMAND}" -E sleep
                                                   "${settle_delay}"
      )
      set_tests_properties (
        "${settle_test_name}" PROPERTIES DEPENDS
                                         "${XPACK_LAST_OPENOCD_TEST_NAME}"
      )
      set (openocd_depends "${settle_test_name}")
    else ()
      set (openocd_depends "${XPACK_LAST_OPENOCD_TEST_NAME}")
    endif ()
  endif ()

  add_test (
    NAME "${arg_NAME}"
    COMMAND
      "${openocd_binary}${extension}" ${XPACK_OPENOCD_ARGS} -c
      "program ${elf_name}.elf verify" ${run_args} -c "arm semihosting enable"
      -c "${semihosting_cmdline}" -c "reset halt" -c "resume"
  )

  if (openocd_depends)
    set_tests_properties ("${arg_NAME}" PROPERTIES DEPENDS "${openocd_depends}")
  endif ()

  set (
    XPACK_LAST_OPENOCD_TEST_NAME
    "${arg_NAME}"
    PARENT_SCOPE
  )

  message (VERBOSE "T> ${arg_NAME}")

endfunction ()

# -----------------------------------------------------------------------------
