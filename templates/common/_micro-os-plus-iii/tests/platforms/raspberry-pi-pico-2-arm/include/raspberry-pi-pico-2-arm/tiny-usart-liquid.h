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
 * @brief The minimal USART driver of the Raspberry Pi Pico 2.
 *
 * @details
 * Declares and defines the `platform::tiny_usart` class, used by
 * `test-tiny-usart.h`, directly on the RP2350 CMSIS register structures
 * (UART0, IO_BANK0, and RESETS), with the bit-field names of the register
 * headers of the Pico SDK; no SDK library is linked. All the definitions
 * are inline, so the tests that do not use the USART are not affected. The
 * header is C++ only.
 */

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_TINY_USART_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_TINY_USART_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cmsis_device.h>

// Only the register-definition headers of the Pico SDK are used below (no
// SDK library is linked); they provide the bit-field names, with the CMSIS
// register structures of `<cmsis_device.h>`, as the LED driver does.
#include "hardware/platform_defs.h"
#include "hardware/regs/io_bank0.h"
#include "hardware/regs/pads_bank0.h"
#include "hardware/regs/resets.h"
#include "hardware/regs/uart.h"

#include <cstddef>
#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the first UART (`UART0`) of the RP2350.
   *
   * @details
   * The UART is the Arm PrimeCell PL011, clocked from `clk_peri`, which
   * the system clock driver sets to the frequency of `clk_sys`. The driver
   * computes the divisors from `SystemCoreClock`.
   * It always uses 8 data bits, no parity, one stop bit, and no flow
   * control. The transmitter uses GPIO0, which the Raspberry Pi Pico 2 routes
   * to
   * the UART of the Raspberry Pi Debug Probe, when the two are wired
   * together. The driver can only transmit, by polling; it uses no
   * interrupts, no DMA, and no buffers.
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
     * The destructor leaves the UART unchanged.
     */
    ~tiny_usart () = default;

    /**
     * @brief Open the UART.
     *
     * @details
     * It releases the UART and the pins from reset, routes GPIO0 to the
     * UART, programs the divisors, and enables the FIFOs and the
     * transmitter.
     *
     * @param baud_rate The baud rate.
     */
    void
    open (std::uint32_t baud_rate = 115200U);

    /**
     * @brief Write bytes, waiting until all of them were accepted.
     *
     * @details
     * It polls the `TXFF` flag before each byte. The UART must be open.
     *
     * @param data The bytes to write.
     * @param size The number of bytes.
     */
    void
    write (const void* data, std::size_t size);

    /**
     * @brief Close the UART.
     *
     * @details
     * It waits until all the characters were transmitted, then disables the
     * UART and returns GPIO0 to its reset
     * function.
     */
    void
    close (void);
  };

  // --------------------------------------------------------------------------

// The UART0, IO_BANK0, PADS_BANK0, and RESETS macros of the CMSIS header, and
// the `uart0` macro of the Pico SDK, expand to C-style casts; silence the
// resulting warning at each expansion site below.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

  /**
   * @details
   * The divisors follow the algorithm of `uart_set_baudrate()` of the Pico
   * SDK: eight times the ratio of `clk_peri` to the baud rate, with seven
   * fraction bits, is rounded to the six fraction bits of the UART. The line
   * control register is written after the divisors, since the write
   * latches them. The
   * `SystemCoreClock` variable must be up to date, which the startup hook
   * of the platform does.
   *
   * Releasing the blocks from reset is harmless if they are already out
   * of reset.
   */
  inline void
  tiny_usart::open (std::uint32_t baud_rate)
  {
    RESETS->RESET = RESETS->RESET
                    & ~(RESETS_RESET_UART0_BITS | RESETS_RESET_IO_BANK0_BITS
                        | RESETS_RESET_PADS_BANK0_BITS);
    while ((RESETS->RESET_DONE
            & (RESETS_RESET_UART0_BITS | RESETS_RESET_IO_BANK0_BITS
               | RESETS_RESET_PADS_BANK0_BITS))
           != (RESETS_RESET_UART0_BITS | RESETS_RESET_IO_BANK0_BITS
               | RESETS_RESET_PADS_BANK0_BITS))
      {
        // Busy wait for the blocks to come out of reset.
      }

    // Route GPIO0 to the UART, leaving the other settings of the pad at
    // their reset values.
    IO_BANK0->GPIO0_CTRL = (IO_BANK0_GPIO0_CTRL_FUNCSEL_VALUE_UART0_TX
                            << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB);

    // Unlike on the RP2040, the RP2350 pads are isolated after each reset
    // (ISO is 1); while isolated, the pad ignores the output of the UART.
    // Remove the isolation after the function is selected, in the order of
    // the `gpio_set_function()` function of the Pico SDK.
    PADS_BANK0->GPIO0 = PADS_BANK0->GPIO0 & ~PADS_BANK0_GPIO0_ISO_BITS;

    std::uint32_t divisor
        = (8U * static_cast<std::uint32_t> (SystemCoreClock)) / baud_rate;
    std::uint32_t integer = divisor >> 7;
    std::uint32_t fraction = ((divisor & 0x7FU) + 1U) / 2U;
    if (integer == 0U)
      {
        integer = 1U;
        fraction = 0U;
      }
    else if (integer >= 65535U)
      {
        integer = 65535U;
        fraction = 0U;
      }

    UART0->UARTIBRD = integer;
    UART0->UARTFBRD = fraction;
    UART0->UARTLCR_H
        = (3U << UART_UARTLCR_H_WLEN_LSB) | UART_UARTLCR_H_FEN_BITS;
    UART0->UARTCR = UART_UARTCR_UARTEN_BITS | UART_UARTCR_TXE_BITS;
  }

  /**
   * @details
   * The `TXFF` flag is set while the transmit FIFO is full.
   */
  inline void
  tiny_usart::write (const void* data, std::size_t size)
  {
    const std::uint8_t* p = static_cast<const std::uint8_t*> (data);

    for (std::size_t i = 0; i < size; ++i)
      {
        while ((UART0->UARTFR & UART_UARTFR_TXFF_BITS) != 0U)
          {
          }
        UART0->UARTDR = p[i];
      }
  }

  /**
   * @details
   * The `BUSY` flag is set until the last stop bit was sent; waiting for
   * it avoids losing the end of the output when the program ends.
   */
  inline void
  tiny_usart::close (void)
  {
    while ((UART0->UARTFR & UART_UARTFR_BUSY_BITS) != 0U)
      {
      }
    UART0->UARTCR = 0U;
    IO_BANK0->GPIO0_CTRL = (IO_BANK0_GPIO0_CTRL_FUNCSEL_VALUE_NULL
                            << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB);
  }

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_TINY_USART_H_

// ----------------------------------------------------------------------------
