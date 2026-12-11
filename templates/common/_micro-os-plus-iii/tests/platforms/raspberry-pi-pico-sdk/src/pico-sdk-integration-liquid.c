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
 * The platform links the startup code, the linker script, and some
 * drivers of the Pico SDK, but not `pico_runtime` and `pico_stdlib`;
 * this file provides the definitions those libraries would otherwise
 * supply, hands the reset over to the µOS++ startup, and adds the
 * link-time tripwires that reject the SDK libraries which must not be
 * linked.
 */

// ----------------------------------------------------------------------------

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif // defined(OS_USE_OS_APP_CONFIG_H)

#include <cmsis-plus/cortexm/exception-handlers.h>
#include <cmsis-plus/rtos/os-c-decls.h>

#include <pico.h>
#include <pico/runtime.h>

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

/**
 * @brief Continue the reset with the µOS++ IIIe startup.
 *
 * @details
 * The reset handler of the SDK (`_reset_handler()` in `pico_crt0`)
 * copies the `.data` sections, clears the `.bss` section, then calls
 * `runtime_init()`, `main()`, and `exit()`. Without `pico_runtime`,
 * `runtime_init()` is only an empty weak function of `crt0`; this
 * definition replaces it, and never returns, so `crt0` does not call
 * `main()`.
 *
 * `Reset_Handler()` of µOS++ IIIe sets the main stack pointer, disables
 * the interrupts, fills the main stack with the pattern used to measure
 * its usage, and calls `_start()`, which initialises the `.data` and
 * `.bss` sections again, then runs the startup hooks, the static
 * constructors (and the SDK initialisers in `__preinit_array`), and
 * `main()`.
 *
 * It is not marked `noreturn`, since the declaration of
 * `Reset_Handler()` is not.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing; it does not return.
 */
void
runtime_init (void)
{
  Reset_Handler ();
}

// ----------------------------------------------------------------------------

/**
 * @brief The SysTick exception handler.
 *
 * @details
 * The RTOS uses SysTick as the system timer; the handler forwards each
 * tick to `os_systick_handler()`, which keeps track of the time. It
 * replaces the empty weak handler of µOS++ IIIe; on the
 * `raspberry-pi-pico` platform it is defined by the device package,
 * which is not used here.
 *
 * The SDK vector table refers to it as `isr_systick`, renamed to
 * `SysTick_Handler` by `cmsis/rename_exceptions.h`, as are the other
 * Cortex-M exception handlers defined by µOS++ IIIe and its Cortex-M
 * port (`NMI_Handler()`, `HardFault_Handler()`, `SVC_Handler()`, and
 * `PendSV_Handler()`).
 *
 * It returns without any effect while the scheduler is not started.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void __attribute__ ((section (".after_vectors")))
SysTick_Handler (void)
{
  os_systick_handler ();
}

// ----------------------------------------------------------------------------

#if defined(NDEBUG)

/**
 * @brief Report a failed `hard_assert()` of the SDK.
 *
 * @details
 * In release builds, the SDK `hard_assert()` calls this function, which
 * is defined by `pico_runtime`, not linked here. As in the SDK, it calls
 * `panic()` (from `pico_platform_panic`), which writes the message to
 * the standard output (semihosting) and calls `_exit(1)`, so the test
 * fails.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void
hard_assertion_failure (void)
{
  panic ("Hard assert");
}

#endif // defined(NDEBUG)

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
