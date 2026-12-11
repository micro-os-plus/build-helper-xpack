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
 * @brief The table of the interrupt vectors of the STM32H533xx.
 *
 * @details
 * The table starts with the initial value of the main stack pointer and
 * the Cortex-M exception handlers, defined by the µOS++ startup code, the
 * RTOS, and the Cortex-M port, followed by the device interrupt handlers.
 * The list of the device interrupt handlers was generated from the
 * `startup_stm32h533xx.s` file of the `device-stm32h533ret6-cubemx` package,
 * which is not linked.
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
void WWDG_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void PVD_AVD_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RTC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RTC_S_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TAMP_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RAMCFG_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FLASH_S_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GTZC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RCC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RCC_S_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI5_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI6_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI7_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI8_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI9_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI10_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI11_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI12_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI13_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI14_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void EXTI15_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel0_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel5_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel6_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA1_Channel7_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void IWDG_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SAES_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void ADC1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void DAC1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FDCAN1_IT0_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FDCAN1_IT1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM1_BRK_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM1_UP_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM1_TRG_COM_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM5_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM6_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C2_EV_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C2_ER_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SPI3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void USART1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void USART2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void USART3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void UART4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void UART5_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void LPUART1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void LPTIM1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM8_BRK_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM8_UP_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM8_TRG_COM_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM8_CC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void ADC2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void LPTIM2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM15_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void USB_DRD_FS_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void CRS_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void UCPD1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FMC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void OCTOSPI1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SDMMC1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C3_EV_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I2C3_ER_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void SPI4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void USART6_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel0_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel2_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel3_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel4_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel5_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel6_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void GPDMA2_Channel7_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FPU_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void ICACHE_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void DCACHE1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void DCMI_PSSI_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FDCAN2_IT0_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void FDCAN2_IT1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void DTS_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void RNG_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void OTFDEC1_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void AES_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void HASH_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void PKA_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void CEC_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void TIM12_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I3C1_EV_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I3C1_ER_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I3C2_EV_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));
void I3C2_ER_IRQHandler(void) __attribute__ ((weak, alias ("Default_Handler")));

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

#if defined(__GNUC__)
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
    // External Interrupt Handlers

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
    0,
    0,
    USB_DRD_FS_IRQHandler,
    CRS_IRQHandler,
    UCPD1_IRQHandler,
    FMC_IRQHandler,
    OCTOSPI1_IRQHandler,
    SDMMC1_IRQHandler,
    I2C3_EV_IRQHandler,
    I2C3_ER_IRQHandler,
    SPI4_IRQHandler,
    0,
    0,
    USART6_IRQHandler,
    0,
    0,
    0,
    0,
    GPDMA2_Channel0_IRQHandler,
    GPDMA2_Channel1_IRQHandler,
    GPDMA2_Channel2_IRQHandler,
    GPDMA2_Channel3_IRQHandler,
    GPDMA2_Channel4_IRQHandler,
    GPDMA2_Channel5_IRQHandler,
    GPDMA2_Channel6_IRQHandler,
    GPDMA2_Channel7_IRQHandler,
    0,
    0,
    0,
    0,
    0,
    FPU_IRQHandler,
    ICACHE_IRQHandler,
    DCACHE1_IRQHandler,
    0,
    0,
    DCMI_PSSI_IRQHandler,
    FDCAN2_IT0_IRQHandler,
    FDCAN2_IT1_IRQHandler,
    0,
    0,
    DTS_IRQHandler,
    RNG_IRQHandler,
    OTFDEC1_IRQHandler,
    AES_IRQHandler,
    HASH_IRQHandler,
    PKA_IRQHandler,
    CEC_IRQHandler,
    TIM12_IRQHandler,
    0,
    0,
    I3C1_EV_IRQHandler,
    I3C1_ER_IRQHandler,
    0,
    0,
    0,
    0,
    0,
    0,
    I3C2_EV_IRQHandler,
    I3C2_ER_IRQHandler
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
