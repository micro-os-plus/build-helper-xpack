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
 * @brief The minimal USART driver of the Nucleo-H533RE.
 *
 * @details
 * Declares and defines the `platform::tiny_usart` class, used by
 * `test-tiny-usart.h`, directly on the STM32H533 CMSIS register structures
 * (`USART2`, `GPIOA`, and `RCC`); it calls no HAL or BSP function. All the
 * definitions are inline, so the tests that do not use the USART are not
 * affected. The header is C++ only.
 */

#ifndef PLATFORM_NUCLEO_H533RE_TINY_USART_H_
#define PLATFORM_NUCLEO_H533RE_TINY_USART_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cmsis_device.h>

#include <cstddef>
#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the second USART (`USART2`) of the STM32H533.
   *
   * @details
   * The USART is clocked from the APB1 clock (PCLK1), whose frequency the
   * driver computes from `SystemCoreClock` and from the APB1 prescaler.
   * It always uses 8 data bits, no parity, one stop bit, and no flow
   * control. The transmitter uses PA2, which the Nucleo-H533RE routes to
   * the virtual COM port of the on-board ST-LINK, with no wiring needed.
   * The driver can only transmit, by polling; it uses no interrupts, no
   * DMA, and no buffers.
   */
  class tiny_usart
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware.
     */
    tiny_usart () = default;

    /**
     * @brief Deleted copy constructor.
     *
     * @details
     * The driver represents a unique hardware resource.
     */
    tiny_usart (const tiny_usart&) = delete;

    /**
     * @brief Deleted copy assignment.
     *
     * @details
     * The driver represents a unique hardware resource.
     *
     * @return Not applicable.
     */
    tiny_usart&
    operator= (const tiny_usart&)
        = delete;

    /**
     * @brief Destroy the driver.
     *
     * @details
     * The destructor leaves the USART unchanged.
     */
    ~tiny_usart () = default;

    /**
     * @brief Open the USART.
     *
     * @details
     * It enables the clocks of the USART and of the GPIO port, programs the
     * baud rate, enables the transmitter, and routes PA2 to the USART.
     *
     * @param baud_rate The baud rate, up to the frequency of PCLK1 divided
     *  by 16.
     */
    void
    open (std::uint32_t baud_rate = 115200U);

    /**
     * @brief Write bytes, waiting until all of them were accepted.
     *
     * @details
     * It polls the `TXE` flag before each byte. The USART must be open.
     *
     * @param data The bytes to write.
     * @param size The number of bytes.
     */
    void
    write (const void* data, std::size_t size);

    /**
     * @brief Close the USART.
     *
     * @details
     * It waits until all the characters were transmitted, then disables the
     * USART and returns PA2 to its reset function. The USART must be open.
     */
    void
    close (void);
  };

  // --------------------------------------------------------------------------

// The USART2, GPIOA, and RCC macros of the CMSIS header expand to C-style
// casts; silence the resulting warning at each expansion site below.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

  /**
   * @details
   * With the oversampling by 16, the content of the baud rate register,
   * which has four fraction bits, is the ratio of PCLK1 to the baud rate;
   * it is rounded to the nearest integer. The `SystemCoreClock` variable
   * must be up to date, which the startup hook of the platform does.
   *
   * Enabling the clocks is harmless if they are already enabled. The
   * registers are read back after the write, since the peripherals need a
   * few cycles before the first access.
   *
   * The transmitter is enabled before the pin is switched to the USART, so
   * that the line goes directly to the idle level.
   */
  inline void
  tiny_usart::open (std::uint32_t baud_rate)
  {
    RCC->AHB2ENR = RCC->AHB2ENR | RCC_AHB2ENR_GPIOAEN;
    RCC->APB1LENR = RCC->APB1LENR | RCC_APB1LENR_USART2EN;
    static_cast<void> (RCC->AHB2ENR);
    static_cast<void> (RCC->APB1LENR);

    // The APB1 prescaler is 1 if the most significant bit of the field is
    // clear; otherwise the other two bits select 2, 4, 8, or 16.
    std::uint32_t ppre1
        = (RCC->CFGR2 & RCC_CFGR2_PPRE1_Msk) >> RCC_CFGR2_PPRE1_Pos;
    std::uint32_t shift = ((ppre1 & 4U) != 0U) ? ((ppre1 & 3U) + 1U) : 0U;
    std::uint32_t pclk1_hz
        = static_cast<std::uint32_t> (SystemCoreClock) >> shift;

    std::uint32_t divisor = (pclk1_hz + (baud_rate / 2U)) / baud_rate;
    if (divisor < 16U)
      {
        divisor = 16U;
      }
    else if (divisor > 0xFFFFU)
      {
        divisor = 0xFFFFU;
      }

    // 8 data bits, no parity, oversampling by 16, FIFO disabled.
    USART2->CR1 = 0U;

    // With the USART disabled, select PCLK1 as its clock (the reset value).
    RCC->CCIPR1 = RCC->CCIPR1 & ~RCC_CCIPR1_USART2SEL_Msk;

    USART2->CR2 = 0U; // One stop bit.
    USART2->CR3 = 0U; // No flow control, no DMA.
    USART2->PRESC = 0U; // The clock is not divided.
    USART2->BRR = divisor;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE;

    // Select the alternate function 7 (USART2_TX) for PA2, leaving the other
    // settings of the pin at their reset values (push-pull, no pull).
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~GPIO_AFRL_AFSEL2_Msk)
                    | (7U << GPIO_AFRL_AFSEL2_Pos);
    GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODE2_Msk) | GPIO_MODER_MODE2_1;
  }

  /**
   * @details
   * The `TXE` flag is set while the transmit data register is empty.
   */
  inline void
  tiny_usart::write (const void* data, std::size_t size)
  {
    const std::uint8_t* p = static_cast<const std::uint8_t*> (data);

    for (std::size_t i = 0; i < size; ++i)
      {
        while ((USART2->ISR & USART_ISR_TXE_TXFNF) == 0U)
          {
          }
        USART2->TDR = p[i];
      }
  }

  /**
   * @details
   * The `TC` flag is set after the last stop bit was sent; waiting for it
   * avoids losing the end of the output when the program ends. The clocks
   * remain enabled.
   */
  inline void
  tiny_usart::close (void)
  {
    while ((USART2->ISR & USART_ISR_TC) == 0U)
      {
      }

    // Return the pin to its reset function (analog) before disabling the
    // transmitter.
    GPIOA->MODER = GPIOA->MODER | GPIO_MODER_MODE2_Msk;
    GPIOA->AFR[0] = GPIOA->AFR[0] & ~GPIO_AFRL_AFSEL2_Msk;

    USART2->CR1 = 0U;
  }

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_NUCLEO_H533RE_TINY_USART_H_

// ----------------------------------------------------------------------------
