# platforms/nucleo-h745zi-cm4

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Note: It cannot be a static library, since it makes extensive use of `weak` symbols.

## Source files

This platform does not use STM32CubeMX or the STM32H7xx HAL for
hardware bring-up (unlike the sibling nucleo-h745zi-cm4-cubemx platform);
everything is implemented directly on the CMSIS registers, driven from
`src/hooks.cpp`:

- `micro_os_plus_startup_initialise_hardware_early_hook()` — called
  from `_start()`, before the data & bss sections are initialised;
  instantiates `device::system_clock` and calls its
  `initialise()` to read back the system clock configured by the
  Cortex-M7 core (see the nucleo-h745zi-cm7 platform), assigning the result
  to `SystemCoreClock`.
- `micro_os_plus_startup_initialise_hardware_hook()` — called after the
  data & bss sections are initialised; calls `SystemInit()`
  (`device-stm32h745zi/src/system-stm32h745xx.cpp`, not the CubeMX-generated
  one),
  which refreshes `SystemCoreClock` from the still-correctly-configured
  RCC hardware registers via `SystemCoreClockUpdate()` — needed because
  the early hook's own write to `SystemCoreClock` above does not
  survive the `.bss` clear that happens between the two hooks. It does
  not touch the FPU access bits or the vector table offset, both
  already handled earlier, in the architecture-cortexm `Reset_Handler`.
- `micro_os_plus_startup_post_init_array_hook`/
  `micro_os_plus_startup_finalise_hardware_hook` — instantiate
  `activity_led` (`platform::led_green`,
  `src/led-green.cpp`, implemented directly on `RCC`/`GPIOB`, unlike the
  HAL-based nucleo-h745zi-cm4-cubemx one), turning it on/off around the
  application's run. `led_green` has no data members and a trivial
  default constructor, so there is no actual ordering hazard;
  `post_init_array_hook` is used simply as the conventional point, once
  the C++ runtime is fully up, to touch peripherals.

## Dual-core boot

The STM32H745 has two cores. This platform builds the Cortex-M4 image, which
runs from the second flash bank (`0x08100000`) and the D2 domain SRAM.

The OpenOCD invocation below enables both flash banks and both cores
(`set DUAL_BANK 1`, `set DUAL_CORE 1`), halts both cores, and selects the
Cortex-M4 core (`stm32h7x.cpu1`), which is the only one reset (with
`vectreset`, which does not reset the system) and resumed. Without these,
OpenOCD attaches to the Cortex-M7 core, and the output seen is that of
whatever firmware is in the first flash bank, not of the test program. The
Cortex-M7 core remains halted during the test, so the Cortex-M4 test program
must not wait for the Cortex-M7 core to release it.

## OpenOCD invocation

To run the tests, invoke them via OpenOCD:

```sh
openocd \
      -c "gdb port disabled" \
      -c "tcl port disabled" \
      -c "telnet port disabled" \
      -f interface/stlink-dap.cfg \
      -c "adapter speed 5000" \
      -c "set DUAL_BANK 1" \
      -c "set DUAL_CORE 1" \
      -f target/stm32h7x.cfg \
      -c "program test.elf verify" \
      -c "targets stm32h7x.cpu0" \
      -c "halt" \
      -c "targets stm32h7x.cpu1" \
      -c "halt" \
      -c "cortex_m reset_config vectreset" \
      -c "arm semihosting enable" \
      -c "arm semihosting_cmdline test one two" \
      -c "reset halt" \
      -c "resume"
```
