/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief The integration of µOS++ IIIe with the Pico SDK libraries.
 *
 * @details
 * The link-time tripwires which reject the SDK libraries that must not be
 * linked. The definitions needed by the other SDK libraries are in the
 * `-sdk` device of the `raspberrypi` package.
 */

// ----------------------------------------------------------------------------

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif // defined(OS_USE_OS_APP_CONFIG_H)

#include <cmsis-plus/cortexm/exception-handlers.h>

#include <cmsis_device.h>

// ----------------------------------------------------------------------------
// Link-time tripwires.
//
// This platform must not link `pico_stdio`, `pico_printf`, or
// `pico_malloc` (they come with `pico_stdlib` and `pico_runtime`). If
// they were linked, the build might still succeed, with `printf()`
// redirected to the SDK stdio drivers (the test output lost from
// semihosting), the SDK formatter replacing that of newlib, and the SDK
// `malloc()` wrappers.
//
// Each of these libraries defines the `__wrap_*` function below;
// defining it here too turns their presence into a `multiple definition`
// link error, naming the function. The SDK libraries are compiled as
// objects directly into the executable (CMake INTERFACE libraries, not
// archives), so the duplicate is always detected, before
// `--gc-sections` discards these unused functions.

/**
 * @brief Stop, if a tripwire function is ever called.
 *
 * @details
 * The tripwire functions are never called; should one be reached (a
 * `--wrap` option present without its library), stop in the debugger,
 * or wait for interrupts.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing; it does not return.
 */
static void __attribute__ ((noreturn))
tripwire_trap (void)
{
#if defined(DEBUG)
  __DEBUG_BKPT ();
#endif
  while (1)
    {
      __WFI ();
    }
}

/**
 * @brief Tripwire for `pico_stdio`.
 *
 * @details
 * Fails the link if `pico_stdio` is linked.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void
__wrap_printf (void);

void
__wrap_printf (void)
{
  tripwire_trap ();
}

/**
 * @brief Tripwire for `pico_printf`.
 *
 * @details
 * Fails the link if `pico_printf` is linked.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void
__wrap_vsnprintf (void);

void
__wrap_vsnprintf (void)
{
  tripwire_trap ();
}

/**
 * @brief Tripwire for `pico_malloc`.
 *
 * @details
 * Fails the link if `pico_malloc` is linked.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void
__wrap_malloc (void);

void
__wrap_malloc (void)
{
  tripwire_trap ();
}

// ----------------------------------------------------------------------------
