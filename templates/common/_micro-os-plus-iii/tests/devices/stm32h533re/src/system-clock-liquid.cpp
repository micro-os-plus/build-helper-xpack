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
 * @brief Definitions of the system clock driver of the STM32H533.
 *
 * @details
 * The driver is implemented directly on the CMSIS register structures of
 * `<cmsis_device.h>`; the constants below define the clock tree.
 */

// ----------------------------------------------------------------------------

#include "stm32h533re/system-clock.h"

#include <cmsis_device.h>

#include <cstdint>

// ----------------------------------------------------------------------------

// The RCC/FLASH/PWR macros below expand to C-style pointer casts (e.g.
// `((RCC_TypeDef*) RCC_BASE)`); silence the resulting warning at each
// expansion site below, since `<cmsis_device.h>` only covers the casts
// made while parsing `stm32h5xx.h` itself, not the macro uses here.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

namespace device
{
  /**
   * @brief The frequency of the HSE crystal, in Hz.
   *
   * @details
   * The 24 MHz X3 crystal of the Nucleo-H533RE, populated and selected by
   * default on this board; it matches `RCC.HSE_VALUE` in the
   * `stm32cubemx.ioc` of the device package.
   */
  static constexpr std::uint32_t hse_hz = 24'000'000;

  /**
   * @brief The input divider of PLL1 (PLL1M).
   *
   * @details
   * 24 MHz / 3 = 8 MHz at the VCO input (VCIRANGE_3, 8 to 16 MHz).
   */
  static constexpr std::uint32_t pll_m = 3;

  /**
   * @brief The fractional part of the multiplier of PLL1 (PLL1FRACN).
   *
   * @details
   * 4096 / 8192 = 0.5; with N = 62, the multiplier is 62.5, for a 500 MHz
   * VCO (wide range, 192 to 836 MHz).
   */
  static constexpr std::uint32_t pll_fracn = 4096;

  /**
   * @brief The N1 field of RCC_PLL1DIVR.
   *
   * @details
   * The fields of RCC_PLL1DIVR hold the value minus 1; 61 selects N = 62.
   */
  static constexpr std::uint32_t pll_n_field = 61;

  /**
   * @brief The P1 field of RCC_PLL1DIVR.
   *
   * @details
   * 1 selects P = 2: 500 MHz / 2 = 250 MHz SYSCLK, the maximum HCLK of the
   * STM32H533. Only the P output is enabled, to feed SYSCLK.
   */
  static constexpr std::uint32_t pll_p_field = 1;

  /**
   * @brief The Q1 field of RCC_PLL1DIVR.
   *
   * @details
   * 1 selects Q = 2, the minimum divisor; the Q output is not enabled.
   */
  static constexpr std::uint32_t pll_q_field = 1;

  /**
   * @brief The R1 field of RCC_PLL1DIVR.
   *
   * @details
   * 1 selects R = 2, the minimum divisor; the R output is not enabled.
   */
  static constexpr std::uint32_t pll_r_field = 1;

  /**
   * @details
   * The voltage scale is raised first, then PLL1 is configured and
   * locked, the flash latency is raised for the target frequency, and
   * only then SYSCLK is switched; when decreasing the frequency, the
   * order of the last two steps must be reversed.
   *
   * The busy waits have no timeout; if the crystal is not populated,
   * the startup hangs waiting for HSERDY.
   */
  std::uint32_t
  system_clock::initialise (void)
  {
    // Select voltage scale 0 (required for HCLK above roughly
    // 200 MHz) and wait for the regulator to reach it.
    PWR->VOSCR = (PWR->VOSCR & ~PWR_VOSCR_VOS_Msk) | PWR_VOSCR_VOS_Msk;
    while (!(PWR->VOSSR & PWR_VOSSR_VOSRDY))
      {
        // Busy wait for the regulator to reach the new voltage scale.
      }

    // Bring up HSE on the on-board 24 MHz X3 crystal; not bypass, as
    // this board's default wiring drives an actual crystal on
    // OSC_IN/OSC_OUT, unlike F411RE/F767ZI's ST-LINK MCO signal.
    RCC->CR = RCC->CR | RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY))
      {
        // Busy wait for HSE to stabilise (or, if the crystal is not
        // actually populated on this board, forever).
      }

    // Configure PLL1's fractional divider and integer dividers while
    // PLL1FRACEN is still clear (its reset state, since PLL1 has not
    // been touched yet); no on-the-fly FRACN update dance is needed
    // for this cold bring-up.
    RCC->PLL1FRACR = pll_fracn << RCC_PLL1FRACR_PLL1FRACN_Pos;

    RCC->PLL1DIVR = (pll_n_field << RCC_PLL1DIVR_PLL1N_Pos)
                    | (pll_p_field << RCC_PLL1DIVR_PLL1P_Pos)
                    | (pll_q_field << RCC_PLL1DIVR_PLL1Q_Pos)
                    | (pll_r_field << RCC_PLL1DIVR_PLL1R_Pos);

    // Configure PLL1, sourced from HSE (PLL1SRC = 0b11): VCI range
    // 8-16 MHz (PLL1RGE = 0b11), fractional mode enabled (latching
    // the FRACN value written above), wide VCO range, 192-836 MHz
    // (PLL1VCOSEL left clear), and only the P output enabled.
    RCC->PLL1CFGR = RCC_PLL1CFGR_PLL1SRC_0 | RCC_PLL1CFGR_PLL1SRC_1
                    | RCC_PLL1CFGR_PLL1RGE_0 | RCC_PLL1CFGR_PLL1RGE_1
                    | RCC_PLL1CFGR_PLL1FRACEN
                    | (pll_m << RCC_PLL1CFGR_PLL1M_Pos) | RCC_PLL1CFGR_PLL1PEN;

    RCC->CR = RCC->CR | RCC_CR_PLL1ON;
    while (!(RCC->CR & RCC_CR_PLL1RDY))
      {
        // Busy wait for PLL1 to lock.
      }

    // Raise the flash latency (5 wait states) and the high-frequency
    // write delay for the target HCLK before switching to it below
    // (the reverse order is required when decreasing the frequency).
    FLASH->ACR
        = (FLASH->ACR & ~(FLASH_ACR_LATENCY_Msk | FLASH_ACR_WRHIGHFREQ_Msk))
          | FLASH_ACR_LATENCY_5WS | FLASH_ACR_WRHIGHFREQ_1;

    // AHB (HCLK), APB1 (PCLK1), APB2 (PCLK2) and APB3 (PCLK3) all
    // undivided (250 MHz, at their maxima); already the case at
    // reset, set explicitly for clarity.
    RCC->CFGR2 = RCC->CFGR2
                 & ~(RCC_CFGR2_HPRE_Msk | RCC_CFGR2_PPRE1_Msk
                     | RCC_CFGR2_PPRE2_Msk | RCC_CFGR2_PPRE3_Msk);

    // Switch SYSCLK to PLL1.
    RCC->CFGR1 = (RCC->CFGR1 & ~RCC_CFGR1_SW_Msk) | RCC_CFGR1_SW_Msk;
    while ((RCC->CFGR1 & RCC_CFGR1_SWS_Msk) != RCC_CFGR1_SWS_Msk)
      {
        // Busy wait for the glitchless mux to settle on PLL1.
      }

    return clock_get_frequency_hz ();
  }

  /**
   * @details
   * The VCO frequency uses the fractional N (N + FRACN / 8192), and is
   * computed in fixed point, without floating point; the result is
   * divided by the P divider of PLL1 and by the AHB prescaler.
   */
  std::uint32_t
  system_clock::clock_get_frequency_hz (void)
  {
    // Assumes SYSCLK is sourced from PLL1, fed from HSE, as
    // configured by initialise(); nothing else in this platform
    // changes the source afterwards.
    std::uint32_t m
        = (RCC->PLL1CFGR & RCC_PLL1CFGR_PLL1M_Msk) >> RCC_PLL1CFGR_PLL1M_Pos;
    std::uint32_t n
        = ((RCC->PLL1DIVR & RCC_PLL1DIVR_PLL1N_Msk) >> RCC_PLL1DIVR_PLL1N_Pos)
          + 1;
    std::uint32_t p
        = ((RCC->PLL1DIVR & RCC_PLL1DIVR_PLL1P_Msk) >> RCC_PLL1DIVR_PLL1P_Pos)
          + 1;
    std::uint32_t fracn = (RCC->PLL1FRACR & RCC_PLL1FRACR_PLL1FRACN_Msk)
                          >> RCC_PLL1FRACR_PLL1FRACN_Pos;

    // VCO frequency, in Hz, using the fractional N (N + FRACN / 8192),
    // computed in fixed point (x8192) to avoid floating point.
    std::uint64_t vco_x8192_hz
        = (static_cast<std::uint64_t> (hse_hz) * ((n << 13) + fracn)) / m;
    std::uint32_t pll1clk_hz
        = static_cast<std::uint32_t> (vco_x8192_hz / (8192ULL * p));

    static constexpr std::uint32_t hpre_shift[16]
        = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9 };
    std::uint32_t hpre
        = (RCC->CFGR2 & RCC_CFGR2_HPRE_Msk) >> RCC_CFGR2_HPRE_Pos;

    return pll1clk_hz >> hpre_shift[hpre];
  }

} // namespace device

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------
