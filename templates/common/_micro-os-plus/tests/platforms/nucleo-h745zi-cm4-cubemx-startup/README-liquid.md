# platforms/nucleo-h745zi-cm4-cubemx-startup

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Note: It cannot be a static library, since it makes extensive use of `weak` symbols.

## Source files

- `src/hooks.cpp` — the `micro_os_plus_startup_initialise_hardware_hook`,
  `micro_os_plus_startup_post_init_array_hook` and
  `micro_os_plus_startup_finalise_hardware_hook` hooks (called from
  `micro_os_plus_startup_run_main()`/`exit()`). `initialise_hardware_hook`
  simply calls the CubeMX-generated `cubemx_main()` (`main()` renamed,
  see `device-stm32h745zi/README.md`), which brings up the clocks and configures
  the LD1 pin. The other two hooks instantiate the `activity_led`
  (`platform::led_green`), turning it on/off around the application's
  run. `led_green` has no data members and a trivial default
  constructor, so there is no actual ordering hazard;
  `post_init_array_hook` is used simply as the conventional point,
  once the C++ runtime is fully up, to touch peripherals. No
  `initialise_hardware_early_hook` is needed, as
  `initialise_hardware_hook` already brings up the clocks and the LD1
  pin.
- `src/led-green.cpp` — `platform::led_green`
  driver for the onboard green LED (`LD1`, `PB0`), implemented on top of
  the STM32H7xx HAL's `HAL_GPIO_*()` calls, already linked in via
  `stm32cubemx-cm4-drivers-objects-library` (see
  `device-stm32h745zi/CMakeLists.txt`).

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
