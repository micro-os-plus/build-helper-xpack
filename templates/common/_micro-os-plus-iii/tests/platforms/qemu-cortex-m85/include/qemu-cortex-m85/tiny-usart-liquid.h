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
 * @brief The minimal USART driver of the `mps3-an555` board emulated by
 * QEMU.
 *
 * @details
 * Declares and defines the `platform::tiny_usart` class, used by
 * `test-tiny-usart.h`. All the definitions are inline, so the tests that do not
 * use the USART are not affected. The header is C++ only.
 */

#ifndef PLATFORM_QEMU_CORTEX_M85_TINY_USART_H_
#define PLATFORM_QEMU_CORTEX_M85_TINY_USART_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cstddef>
#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the first UART (`UART0`) of the `mps3-an555` board.
   *
   * @details
   * The UART is the Arm CMSDK APB UART, clocked at 25 MHz by QEMU. It always
   * uses 8 data bits, no parity, one stop bit, and no flow control. The
   * driver can only transmit, by polling; it uses no interrupts, no DMA,
   * and no buffers.
   *
   * QEMU forwards the transmitted characters to the host, as selected by
   * its `-serial` option.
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
     * It programs the baud rate divider and enables the transmitter.
     *
     * @param baud_rate The baud rate, up to the clock of the UART divided
     *  by 16.
     */
    void
    open (std::uint32_t baud_rate = 115200U);

    /**
     * @brief Write bytes, waiting until all of them were accepted.
     *
     * @details
     * It polls the `TXFULL` flag before each byte. The UART must be open.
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
     * It disables the transmitter.
     */
    void
    close (void);

  private:
    /**
     * @brief Get a register of the UART.
     *
     * @details
     * The CMSIS device header of the emulated device does not define the
     * registers of the board, so the address is given here.
     *
     * @param offset The offset of the register.
     * @return A reference to the register.
     */
    static volatile std::uint32_t&
    reg (std::size_t offset);

    /**
     * @brief The base address of the registers of `UART0`.
     *
     * @details
     * The UART is at 0x49303000 in the Non-secure address space; the tests
     * run in the Secure state, so the Secure alias is used.
     */
    static constexpr std::uintptr_t base_address = 0x59303000U;

    /**
     * @brief The offset of the data register.
     */
    static constexpr std::size_t data_offset = 0x00U;

    /**
     * @brief The offset of the state register.
     */
    static constexpr std::size_t state_offset = 0x04U;

    /**
     * @brief The offset of the control register.
     */
    static constexpr std::size_t control_offset = 0x08U;

    /**
     * @brief The offset of the baud rate divider register.
     */
    static constexpr std::size_t baud_divider_offset = 0x10U;

    /**
     * @brief The `TXFULL` bit of the state register.
     */
    static constexpr std::uint32_t state_tx_full = (1U << 0);

    /**
     * @brief The transmitter enable bit of the control register.
     */
    static constexpr std::uint32_t control_tx_enable = (1U << 0);

    /**
     * @brief The clock of the UART.
     *
     * @details
     * It is the `apb_periph_frq` of the QEMU `mps3-an555` machine, not the
     * `SystemCoreClock` of the device.
     */
    static constexpr std::uint32_t pclk_frequency_hz = 25000000U;
  };

  // --------------------------------------------------------------------------

  /**
   * @details
   * The address is the base of the UART plus the offset.
   */
  inline volatile std::uint32_t&
  tiny_usart::reg (std::size_t offset)
  {
    return *reinterpret_cast<volatile std::uint32_t*> (base_address + offset);
  }

  /**
   * @details
   * The divider is written before the transmitter is enabled, since QEMU
   * reports an enabled transmitter with an invalid divider. The minimum
   * divider accepted by the hardware is 16.
   */
  inline void
  tiny_usart::open (std::uint32_t baud_rate)
  {
    reg (baud_divider_offset) = pclk_frequency_hz / baud_rate;
    reg (control_offset) = control_tx_enable;
  }

  /**
   * @details
   * The `TXFULL` flag is cleared by QEMU as soon as the character is
   * passed to the host, so the loop does not wait long.
   */
  inline void
  tiny_usart::write (const void* data, std::size_t size)
  {
    const std::uint8_t* p = static_cast<const std::uint8_t*> (data);

    for (std::size_t i = 0; i < size; ++i)
      {
        while ((reg (state_offset) & state_tx_full) != 0U)
          {
          }
        reg (data_offset) = p[i];
      }
  }

  /**
   * @details
   * The characters already accepted are still transmitted.
   */
  inline void
  tiny_usart::close (void)
  {
    reg (control_offset) = 0U;
  }
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_QEMU_CORTEX_M85_TINY_USART_H_

// ----------------------------------------------------------------------------
