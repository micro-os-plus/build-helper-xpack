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
 * @brief The wrappers that start µOS++ from the CubeMX reset handler.
 *
 * @details
 * The CubeMX `Reset_Handler` initialises the stack pointer, the `.data`
 * and `.bss` sections, calls `SystemInit()`, `__libc_init_array()`, and
 * finally `main()`. The linker options `--wrap=main` and
 * `--wrap=__libc_init_array` redirect these two calls to the functions
 * below, to continue with the µOS++ `_start()`, which repeats the
 * section initialisation, runs the hardware hooks and the static
 * constructors, and then calls `main()`.
 */

// ----------------------------------------------------------------------------

/**
 * @brief The top of the main stack.
 *
 * @details
 * The symbol is defined by the µOS++ linker script; the CubeMX
 * `Reset_Handler` loads its address into the stack pointer, so
 * __wrap_main() compares the stack pointer with it to identify the
 * first call.
 */
extern unsigned int __stack;

/**
 * @brief The µOS++ startup function.
 *
 * @details
 * Defined by the startup code of the RTOS; it initialises the sections,
 * runs the startup hooks and the static constructors, and calls
 * `main()`, which is redirected again to __wrap_main().
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing; it does not return.
 */
extern void
_start (void);

/**
 * @brief The `main()` function of the application.
 *
 * @details
 * The linker resolves this name to the original `main()`, as requested
 * by the `--wrap=main` option.
 *
 * @par Parameters
 *  None.
 * @return The exit code of the application.
 */
extern int
__real_main (void);

/**
 * @brief The replacement of `main()`, for both calls to it.
 *
 * @details
 * Both calls to `main()` end up here:
 *
 * - the first one comes from the CubeMX `Reset_Handler`, with the stack
 *   pointer still at the top of the stack (`__stack`), and continues
 *   with `_start()`;
 * - the second one comes from `_start()`, with a deeper stack, and
 *   continues with the application `main()`.
 *
 * The function is naked and uses only jumps, to leave the stack and the
 * link register unchanged; it compares in `r2` and `r3`, since `r0` and
 * `r1` carry the `argc` and `argv` arguments of the second call. It is
 * referred to only by the linker; the prototype is declared here for
 * `-Wmissing-prototypes`.
 *
 * @par Parameters
 *  None.
 * @return The exit code of the application, returned by
 *  __real_main() to the caller of the second call.
 */
int
__wrap_main (void);

/**
 * @brief The replacement of `__libc_init_array()`, an empty function.
 *
 * @details
 * It silences the call from the CubeMX `Reset_Handler`; the static
 * constructors are run later by the µOS++ `_start()`. It is referred to
 * only by the linker.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void
__wrap___libc_init_array (void);

// ----------------------------------------------------------------------------

__attribute__ ((naked)) int
__wrap_main (void)
{
  __asm__ volatile ("ldr r2, =__stack \n"
                    "mov r3, sp \n"
                    "cmp r2, r3 \n"
                    "bne 1f \n"
                    "b.w _start \n"
                    "1: \n"
                    "b.w __real_main \n"
                    ".ltorg \n");
}

void
__wrap___libc_init_array (void)
{
}

// ----------------------------------------------------------------------------
