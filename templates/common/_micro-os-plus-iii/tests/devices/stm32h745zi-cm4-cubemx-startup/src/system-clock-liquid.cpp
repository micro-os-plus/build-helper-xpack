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
 * @brief Definitions of the system clock driver of the STM32H745.
 *
 * @details
 * The driver is implemented directly on the CMSIS register structures of
 * `<cmsis_device.h>`; the constants below define the clock tree.
 */

// ----------------------------------------------------------------------------

#include "stm32h745zi/system-clock.h"

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

// The RCC/FLASH/PWR macros below expand to C-style pointer casts (e.g.
// `((RCC_TypeDef*) RCC_BASE)`); silence the resulting warning at each
// expansion site below, since `cmsis_device.h` only covers casts
// made while parsing stm32h7xx.h itself, not macro uses here.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

namespace device
{
  /**
   * @brief The frequency of the HSE clock, in Hz.
   *
   * @details
   * PH0/OSC_IN of the Nucleo-H745ZI-Q is fed the MCO output of the ST-LINK,
   * at a nominal 8 MHz, so HSE is used in bypass mode, not as a resonator.
   */
  static constexpr std::uint32_t hse_hz = 8'000'000;

  /**
   * @brief The input divider of PLL1 (DIVM1).
   *
   * @details
   * 8 MHz / 4 = 2 MHz at the VCO input (range 2 to 4 MHz).
   */
  static constexpr std::uint32_t pll_m = 4;

  /**
   * @brief The multiplier of PLL1 (DIVN1).
   *
   * @details
   * 2 MHz * 400 = 800 MHz at the VCO output (wide range); the register
   * holds the value minus 1.
   */
  static constexpr std::uint32_t pll_n = 400;

  /**
   * @brief The P divider of PLL1 (DIVP1).
   *
   * @details
   * 800 MHz / 2 = 400 MHz SYSCLK; the AHB clock, the clock of the Cortex-M4
   * core, is SYSCLK divided by 2, 200 MHz, the maximum of the Cortex-M4
   * core.
   */
  static constexpr std::uint32_t pll_p = 2;

  /**
   * @brief The Q divider of PLL1 (DIVQ1).
   *
   * @details
   * Set to 2, as in the CubeMX code; the Q output is not enabled.
   */
  static constexpr std::uint32_t pll_q = 2;

  /**
   * @brief The R divider of PLL1 (DIVR1).
   *
   * @details
   * Set to 2, as in the CubeMX code; the R output is not enabled.
   */
  static constexpr std::uint32_t pll_r = 2;

  /**
   * @brief The frequency of the HSI oscillator, before its divider, in Hz.
   *
   * @details
   * It is used to compute the frequency when SYSCLK is sourced from HSI,
   * the source after reset; the divider (HSIDIV) is read from RCC_CR.
   */
  static constexpr std::uint32_t hsi_hz = 64'000'000;

  /**
   * @brief The frequency of the CSI oscillator, in Hz.
   *
   * @details
   * It is used to compute the frequency when SYSCLK is sourced from CSI.
   */
  static constexpr std::uint32_t csi_hz = 4'000'000;

  /**
   * @details
   * The flash latency is raised after PLL1 is locked, and before SYSCLK is
   * switched to it; when decreasing the frequency, the order must be
   * reversed.
   *
   * The busy waits have no timeout; if the clock signal of the ST-LINK is
   * missing, the startup hangs waiting for HSERDY.
   */
  std::uint32_t
  system_clock::initialise (void)
  {
    // The supply, the voltage scaling, the oscillators, the PLLs, and the
    // bus dividers are shared by both cores. When the Cortex-M7 core has
    // already switched SYSCLK to PLL1, there is nothing to configure, only
    // to read back; otherwise, for example when the Cortex-M7 core is
    // halted, as in the tests, configure them here, with the same sequence
    // as the Cortex-M7 core (a core must not run this while the other one
    // runs from the clock being reconfigured, which the check above
    // avoids).
    if ((RCC->CFGR & RCC_CFGR_SWS_Msk) == RCC_CFGR_SWS_PLL1)
      {
        return clock_get_frequency_hz ();
      }

    // Supply configuration: the Nucleo-H745ZI-Q board feeds the core
    // domains directly from the SMPS (`PWR_DIRECT_SMPS_SUPPLY`, as in the
    // CubeMX project). The supply configuration can be written only once
    // after power up.
    PWR->CR3 = (PWR->CR3
                & ~(PWR_CR3_SMPSLEVEL | PWR_CR3_SMPSEXTHP | PWR_CR3_SMPSEN
                    | PWR_CR3_LDOEN | PWR_CR3_BYPASS))
               | PWR_CR3_SMPSEN;
    while (!(PWR->CSR1 & PWR_CSR1_ACTVOSRDY))
      {
        // Busy wait for the supply configuration to be applied.
      }

    // Select voltage scale 1 (required for the 400 MHz SYSCLK of the
    // PLL, of which the Cortex-M4 core uses the half, the 200 MHz AHB
    // clock), and wait for the regulator to settle.
    PWR->D3CR = (PWR->D3CR & ~PWR_D3CR_VOS_Msk) | PWR_D3CR_VOS;
    while (!(PWR->D3CR & PWR_D3CR_VOSRDY))
      {
        // Busy wait for the voltage scaling to be ready.
      }

    // Bring up HSE in bypass mode (an external clock signal is being
    // fed in, not a resonator); HSEBYP may only be written while
    // HSEON is cleared, which it already is, at reset.
    RCC->CR = RCC->CR | RCC_CR_HSEBYP;
    RCC->CR = RCC->CR | RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY))
      {
        // Busy wait for HSE to stabilise (or, if the clock signal is
        // not actually present on this board, forever).
      }

    // Configure PLL1, sourced from HSE: input divider, then multiplier
    // and output dividers. DIVx fields hold the value minus 1.
    RCC->PLLCKSELR = (RCC->PLLCKSELR
                      & ~(RCC_PLLCKSELR_PLLSRC_Msk | RCC_PLLCKSELR_DIVM1_Msk))
                     | RCC_PLLCKSELR_PLLSRC_HSE
                     | (pll_m << RCC_PLLCKSELR_DIVM1_Pos);

    // VCO input range 2-4 MHz, wide VCO range (192-836 MHz), no
    // fractional part, only the DIVP1 output enabled.
    RCC->PLLCFGR = (RCC->PLLCFGR
                    & ~(RCC_PLLCFGR_PLL1RGE_Msk | RCC_PLLCFGR_PLL1VCOSEL_Msk
                        | RCC_PLLCFGR_PLL1FRACEN_Msk))
                   | RCC_PLLCFGR_PLL1RGE_1 | RCC_PLLCFGR_DIVP1EN;

    RCC->PLL1DIVR = ((pll_n - 1) << RCC_PLL1DIVR_N1_Pos)
                    | ((pll_p - 1) << RCC_PLL1DIVR_P1_Pos)
                    | ((pll_q - 1) << RCC_PLL1DIVR_Q1_Pos)
                    | ((pll_r - 1) << RCC_PLL1DIVR_R1_Pos);

    RCC->CR = RCC->CR | RCC_CR_PLL1ON;
    while (!(RCC->CR & RCC_CR_PLL1RDY))
      {
        // Busy wait for PLL1 to lock.
      }

    // Raise the flash latency for the target AXI frequency (200 MHz,
    // voltage scale 1) before switching to it below.
    FLASH->ACR = FLASH_ACR_LATENCY_2WS | FLASH_ACR_WRHIGHFREQ_1;

    // SYSCLK/CPU undivided (400 MHz); AHB (HCLK) and all the APBs
    // divided by 2 (200 MHz and 100 MHz).
    RCC->D1CFGR = RCC_D1CFGR_D1CPRE_DIV1 | RCC_D1CFGR_HPRE_DIV2
                  | RCC_D1CFGR_D1PPRE_DIV2;
    RCC->D2CFGR = RCC_D2CFGR_D2PPRE1_DIV2 | RCC_D2CFGR_D2PPRE2_DIV2;
    RCC->D3CFGR = RCC_D3CFGR_D3PPRE_DIV2;

    // Switch SYSCLK to PLL1.
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | RCC_CFGR_SW_PLL1;
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_PLL1)
      {
        // Busy wait for the glitchless mux to settle on PLL1.
      }

    return clock_get_frequency_hz ();
  }

  /**
   * @details
   * The frequency of the SYSCLK source (HSI, CSI, HSE, or PLL1, assumed fed
   * from HSE) is divided by the D1CPRE prescaler, then by the HPRE
   * prescaler, which gives the AHB clock, the clock of the Cortex-M4 core.
   */
  std::uint32_t
  system_clock::clock_get_frequency_hz (void)
  {
    std::uint32_t source_hz = 0;

    switch (RCC->CFGR & RCC_CFGR_SWS_Msk)
      {
      case RCC_CFGR_SWS_HSI:
        source_hz
            = hsi_hz >> ((RCC->CR & RCC_CR_HSIDIV_Msk) >> RCC_CR_HSIDIV_Pos);
        break;

      case RCC_CFGR_SWS_CSI:
        source_hz = csi_hz;
        break;

      case RCC_CFGR_SWS_HSE:
        source_hz = hse_hz;
        break;

      case RCC_CFGR_SWS_PLL1:
        {
          // Assumes PLL1 is fed from HSE, as configured by the
          // Cortex-M7 core, or by initialise().
          std::uint32_t m = (RCC->PLLCKSELR & RCC_PLLCKSELR_DIVM1_Msk)
                            >> RCC_PLLCKSELR_DIVM1_Pos;
          std::uint32_t n
              = ((RCC->PLL1DIVR & RCC_PLL1DIVR_N1_Msk) >> RCC_PLL1DIVR_N1_Pos)
                + 1;
          std::uint32_t p
              = ((RCC->PLL1DIVR & RCC_PLL1DIVR_P1_Msk) >> RCC_PLL1DIVR_P1_Pos)
                + 1;
          source_hz = ((hse_hz / m) * n) / p;
        }
        break;

      default:
        break;
      }

    // D1CPRE: 0xxx = not divided; 1000..1111 = divided by 2, 4, 8, 16,
    // 64, 128, 256, 512.
    static constexpr std::uint32_t div_shift[8] = { 1, 2, 3, 4, 6, 7, 8, 9 };
    std::uint32_t cpre
        = (RCC->D1CFGR & RCC_D1CFGR_D1CPRE_Msk) >> RCC_D1CFGR_D1CPRE_Pos;
    std::uint32_t sysclk_hz
        = (cpre & 0x8) ? (source_hz >> div_shift[cpre & 0x7]) : source_hz;

    // HPRE has the same encoding.
    std::uint32_t hpre
        = (RCC->D1CFGR & RCC_D1CFGR_HPRE_Msk) >> RCC_D1CFGR_HPRE_Pos;

    // The AHB clock, which is the clock of the Cortex-M4 core.
    return (hpre & 0x8) ? (sysclk_hz >> div_shift[hpre & 0x7]) : sysclk_hz;
  }

} // namespace device

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------
