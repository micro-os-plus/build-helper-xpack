/*
 * DO NOT EDIT! Automatically generated from template file:
 * {% raw %}{{fromFilePath}}{% endraw %}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2023-{% raw %}{{currentYear}}{% endraw %} Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief The interrupt vectors of the {{deviceDescription}}.
 *
 * @details
 * The table starts with the initial value of the main stack pointer and
 * the Cortex-M exception handlers, defined by the µOS++ startup code, the
 * RTOS, and the Cortex-M port, followed by the device interrupt handlers.
 * The list of the device interrupt handlers was generated with
 * `convert-startup-to-vectors.mjs` from the file
 * `{{startupFilePath}}`{% if packageName %}
 * of the `{{packageName}}` package{% endif %}, which is not linked.
 */

// clang-format off
// ----------------------------------------------------------------------------

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif // defined(OS_USE_OS_APP_CONFIG_H)

#include "cmsis_device.h"

#include <cmsis-plus/cortexm/exception-handlers.h>

// ----------------------------------------------------------------------------

void __attribute__((weak))
Default_Handler(void);
{%- if isArmArch8m %}

/**
 * @brief The SecureFault handler, a weak alias of Default_Handler().
 *
 * @details
 * µOS++ IIIe declares the SecureFault handler of the Armv8-M Mainline
 * cores, but does not define it; this platform does not use the
 * TrustZone security extension, so it is not expected, and it is
 * handled as an unexpected interrupt.
 */
void __attribute__ ((weak, alias("Default_Handler")))
SecureFault_Handler(void);
{%- endif %}

/**
 * @name Device interrupt handlers
 * @{
 */

/**
 * @brief A device interrupt handler, a weak alias of Default_Handler().
 *
 * @details
 * The documentation applies to all the device interrupt handlers of
 * this group. A handler with the same name defined by the application
 * takes precedence over the alias.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
{% for handler in handlers %}
{%- unless handler.symbol == "0" %}
void __attribute__ ((weak, alias ("Default_Handler")))
{{handler.symbol}}(void);
{%- endunless %}
{%- endfor %}

/** @} */

// ----------------------------------------------------------------------------

/**
 * @brief The top of the main stack.
 *
 * @details
 * The symbol is defined by the linker script; its address is the
 * initial value of the main stack pointer (MSP), loaded by the core from
 * the first entry of the table at reset.
 */
extern uint32_t __stack;

/**
 * @brief The type of the entries of the table of interrupt vectors.
 *
 * @details
 * A pointer to a function without parameters and without a return value;
 * the first entry, the initial stack pointer, is cast to this type.
 */
typedef void
(*handler_ptr_t)(void);

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push

#pragma GCC diagnostic ignored "-Wpedantic"
#endif // defined(__GNUC__)

/**
 * @brief The table of the interrupt vectors.
 *
 * @details
 * The table is placed in the `.isr_vector` section, which the linker
 * script places at the beginning of the flash; the RTOS
 * Reset_Handler() points VTOR to it. The `used` attribute keeps it in
 * the image even when nothing refers to it. The zero entries are the
 * reserved positions.
 */
__attribute__ ((section(".isr_vector"),used))
handler_ptr_t _interrupt_vectors[] =
  {
    // Cortex-M Core Handlers
    (handler_ptr_t) &__stack,          // The Main Stack Pointer (MSP)
    Reset_Handler,                     // The Reset handler

    NMI_Handler,                       // The NMI handler
    HardFault_Handler,                 // The Hard Fault handler
{%- if isArmArch6m %}
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
{%- else %}
    MemManage_Handler,                 // The MPU fault handler
    BusFault_Handler,                  // The Bus Fault handler
    UsageFault_Handler,                // The Usage Fault handler
{%- endif %}
{%- if isArmArch8m %}
    SecureFault_Handler,               // The Secure Fault handler
{%- else %}
    0,                                 // Reserved
{%- endif %}
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    SVC_Handler,                       // The SVCall handler
{%- if isArmArch6m %}
    0,                                 // Reserved
{%- else %}
    DebugMon_Handler,                  // The Debug Monitor handler
{%- endif %}
    0,                                 // Reserved
    PendSV_Handler,                    // The PendSV handler
    SysTick_Handler,                   // The SysTick handler

    // ------------------------------------------------------------------------
    // External Interrupts
{%- for handler in handlers %}
{%- assign comment = handler.comment %}
{%- if handler.symbol == "0" and comment == nil %}{% assign comment = "Reserved" %}{% endif %}
{%- assign padLength = 35 | minus: handler.symbol.size | minus: 1 %}
{%- if padLength < 1 %}{% assign padLength = 1 %}{% endif %}
    {{handler.symbol}},{% if comment %}{{ '                                                  ' | slice: 0, padLength }}// {{comment}}{% endif %}
{%- endfor %}
};

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

/**
 * @brief The handler of the unexpected interrupts.
 *
 * @details
 * It is the target of the weak aliases of the device interrupt
 * handlers, so it runs when an interrupt without a handler defined by
 * the application occurs. In the debug builds (`DEBUG` defined), it
 * first stops at a breakpoint, to notify the debugger; then it waits
 * for interrupts, forever.
 *
 * @par Parameters
 *  None.
 * @par Returns
 *  Nothing.
 */
void __attribute__ ((section(".after_vectors")))
Default_Handler(void)
{
#if defined(DEBUG)
  __DEBUG_BKPT();
#endif
  while (1)
    {
      __WFI();
    }
}

// ----------------------------------------------------------------------------
