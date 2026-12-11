/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2023-{{currentYear}} Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief The interrupt vectors of the STM32H533xx.
 *
 * @details
 * The table starts with the initial value of the main stack pointer and
 * the Cortex-M exception handlers, defined by the µOS++ startup code, the
 * RTOS, and the Cortex-M port, followed by the device interrupt handlers.
 * The list of the device interrupt handlers was generated with
 * `convert-startup-to-vectors.mjs` from the file
 * `stm32cubemx/startup_stm32h533xx.s`
 * of the `device-stm32h533ret6-cubemx` package, which is not linked.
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

void __attribute__ ((weak, alias ("Default_Handler")))
WWDG_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
PVD_AVD_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RTC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RTC_S_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TAMP_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RAMCFG_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FLASH_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FLASH_S_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GTZC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RCC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RCC_S_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI0_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI5_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI6_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI7_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI8_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI9_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI10_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI11_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI12_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI13_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI14_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
EXTI15_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel0_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel5_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel6_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA1_Channel7_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
IWDG_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SAES_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
ADC1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
DAC1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FDCAN1_IT0_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FDCAN1_IT1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM1_BRK_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM1_UP_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM1_TRG_COM_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM1_CC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM5_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM6_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM7_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C1_EV_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C1_ER_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C2_EV_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C2_ER_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SPI1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SPI2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SPI3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
USART1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
USART2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
USART3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
UART4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
UART5_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
LPUART1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
LPTIM1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM8_BRK_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM8_UP_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM8_TRG_COM_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM8_CC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
ADC2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
LPTIM2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM15_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
USB_DRD_FS_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
CRS_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
UCPD1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FMC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
OCTOSPI1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SDMMC1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C3_EV_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I2C3_ER_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
SPI4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
USART6_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel0_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel2_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel3_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel4_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel5_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel6_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
GPDMA2_Channel7_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FPU_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
ICACHE_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
DCACHE1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
DCMI_PSSI_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FDCAN2_IT0_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
FDCAN2_IT1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
DTS_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
RNG_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
OTFDEC1_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
AES_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
HASH_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
PKA_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
CEC_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
TIM12_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I3C1_EV_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I3C1_ER_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I3C2_EV_IRQHandler(void);
void __attribute__ ((weak, alias ("Default_Handler")))
I3C2_ER_IRQHandler(void);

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
    MemManage_Handler,                 // The MPU fault handler
    BusFault_Handler,                  // The Bus Fault handler
    UsageFault_Handler,                // The Usage Fault handler
    SecureFault_Handler,               // The Secure Fault handler
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    SVC_Handler,                       // The SVCall handler
    DebugMon_Handler,                  // The Debug Monitor handler
    0,                                 // Reserved
    PendSV_Handler,                    // The PendSV handler
    SysTick_Handler,                   // The SysTick handler

    // ------------------------------------------------------------------------
    // External Interrupts
    WWDG_IRQHandler,
    PVD_AVD_IRQHandler,
    RTC_IRQHandler,
    RTC_S_IRQHandler,
    TAMP_IRQHandler,
    RAMCFG_IRQHandler,
    FLASH_IRQHandler,
    FLASH_S_IRQHandler,
    GTZC_IRQHandler,
    RCC_IRQHandler,
    RCC_S_IRQHandler,
    EXTI0_IRQHandler,
    EXTI1_IRQHandler,
    EXTI2_IRQHandler,
    EXTI3_IRQHandler,
    EXTI4_IRQHandler,
    EXTI5_IRQHandler,
    EXTI6_IRQHandler,
    EXTI7_IRQHandler,
    EXTI8_IRQHandler,
    EXTI9_IRQHandler,
    EXTI10_IRQHandler,
    EXTI11_IRQHandler,
    EXTI12_IRQHandler,
    EXTI13_IRQHandler,
    EXTI14_IRQHandler,
    EXTI15_IRQHandler,
    GPDMA1_Channel0_IRQHandler,
    GPDMA1_Channel1_IRQHandler,
    GPDMA1_Channel2_IRQHandler,
    GPDMA1_Channel3_IRQHandler,
    GPDMA1_Channel4_IRQHandler,
    GPDMA1_Channel5_IRQHandler,
    GPDMA1_Channel6_IRQHandler,
    GPDMA1_Channel7_IRQHandler,
    IWDG_IRQHandler,
    SAES_IRQHandler,
    ADC1_IRQHandler,
    DAC1_IRQHandler,
    FDCAN1_IT0_IRQHandler,
    FDCAN1_IT1_IRQHandler,
    TIM1_BRK_IRQHandler,
    TIM1_UP_IRQHandler,
    TIM1_TRG_COM_IRQHandler,
    TIM1_CC_IRQHandler,
    TIM2_IRQHandler,
    TIM3_IRQHandler,
    TIM4_IRQHandler,
    TIM5_IRQHandler,
    TIM6_IRQHandler,
    TIM7_IRQHandler,
    I2C1_EV_IRQHandler,
    I2C1_ER_IRQHandler,
    I2C2_EV_IRQHandler,
    I2C2_ER_IRQHandler,
    SPI1_IRQHandler,
    SPI2_IRQHandler,
    SPI3_IRQHandler,
    USART1_IRQHandler,
    USART2_IRQHandler,
    USART3_IRQHandler,
    UART4_IRQHandler,
    UART5_IRQHandler,
    LPUART1_IRQHandler,
    LPTIM1_IRQHandler,
    TIM8_BRK_IRQHandler,
    TIM8_UP_IRQHandler,
    TIM8_TRG_COM_IRQHandler,
    TIM8_CC_IRQHandler,
    ADC2_IRQHandler,
    LPTIM2_IRQHandler,
    TIM15_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    USB_DRD_FS_IRQHandler,
    CRS_IRQHandler,
    UCPD1_IRQHandler,
    FMC_IRQHandler,
    OCTOSPI1_IRQHandler,
    SDMMC1_IRQHandler,
    I2C3_EV_IRQHandler,
    I2C3_ER_IRQHandler,
    SPI4_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    USART6_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    GPDMA2_Channel0_IRQHandler,
    GPDMA2_Channel1_IRQHandler,
    GPDMA2_Channel2_IRQHandler,
    GPDMA2_Channel3_IRQHandler,
    GPDMA2_Channel4_IRQHandler,
    GPDMA2_Channel5_IRQHandler,
    GPDMA2_Channel6_IRQHandler,
    GPDMA2_Channel7_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    FPU_IRQHandler,
    ICACHE_IRQHandler,
    DCACHE1_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    DCMI_PSSI_IRQHandler,
    FDCAN2_IT0_IRQHandler,
    FDCAN2_IT1_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    DTS_IRQHandler,
    RNG_IRQHandler,
    OTFDEC1_IRQHandler,
    AES_IRQHandler,
    HASH_IRQHandler,
    PKA_IRQHandler,
    CEC_IRQHandler,
    TIM12_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    I3C1_EV_IRQHandler,
    I3C1_ER_IRQHandler,
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    0,                                 // Reserved
    I3C2_EV_IRQHandler,
    I3C2_ER_IRQHandler,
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
