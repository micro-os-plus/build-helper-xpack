# platforms/nucleo-f767zi

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M7 tests to run on the ST
NUCLEO-F767ZI board (STM32F767ZIT6), without the STM32CubeMX generated code,
the HAL, or the BSP.

The device definitions (the interrupt vectors, the system clock,
`<cmsis_device.h>`, and the linker scripts) are in the `device-stm32f767zi`
folder (CMake target `micro-os-plus::device-stm32f767zi`); from the
`@micro-os-plus/device-stm32f767zit6-cubemx` package only the CMSIS headers
are used, via the `micro-os-plus::stm32cubemx-cmsis` library.

The platforms with the STM32CubeMX code and the HAL are
`nucleo-f767zi-cubemx` and `nucleo-f767zi-cubemx-startup`.

The code is compiled for the FPU of the Cortex-M7 (`-mcpu=cortex-m7` and
`-mfloat-abi=hard`).

## Prerequisites

- [NUCLEO-F767ZI](https://www.st.com/en/evaluation-tools/nucleo-f767zi.html),
  with the on-board ST-LINK/V2-1 probe
- OpenOCD (`@xpack-dev-tools/openocd`, installed by `xpm`)

## CMake library

The platform is the CMake interface library `micro-os-plus::platform`
(target `micro-os-plus-platform-interface`), defined in `CMakeLists.txt`.
Its sources are compiled with each test, not archived in a static library,
since some of them override weak definitions (the startup hooks and the
exception handlers), which the linker does not take from a library.

It defines the `MICRO_OS_PLUS_PLATFORM_NUCLEO_F767ZI` macro, and links:

- `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port
  (`micro-os-plus::iii-cortexm`)
- `micro-os-plus::device-stm32f767zi`, the device

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/platform.h>` and
  `<nucleo-f767zi/led-green.h>`
- `device-stm32f767zi/include` (via the device library), with
  `<cmsis_device.h>` and `<stm32f767zi/system-clock.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` hook, which
  brings the system clock up to 216 MHz (`device::system_clock`), and the
  `os_startup_initialize_hardware()` hook, which stores the clock frequency
  in `SystemCoreClock` (`SystemCoreClockUpdate()`) and turns the LED on; it
  also defines the `activity_led` (`platform::led_green`).
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (LD1, PB0), implemented directly on the CMSIS registers.

The sources of the device are described in `device-stm32f767zi/README.md`.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x0800_0000-0x081F_FFFF (2 MB)
- RAM: 0x2000_0000-0x2007_FFFF (512 KB, the DTCM, SRAM1, and SRAM2)
- stack: 0x2008_0000 (top of `RAM`)

The main stack (3 KB) is at the top of `RAM`; the free store is between the
end of the static data and the main stack.

The memory map is in `device-stm32f767zi/linker-scripts/mem.ld`; the
sections are in `device-stm32f767zi/linker-scripts/sections-flash.ld`.

## OpenOCD invocation

The tests are run by CTest, with `add_openocd_test()`
(`cmake/common-functions.cmake`); the arguments are in
`cmake/artefacts.cmake`. To run a test manually, program it and run it with
semihosting:

```sh
openocd \
      -c "gdb port disabled" \
      -c "tcl port disabled" \
      -c "telnet port disabled" \
      -f interface/stlink-dap.cfg \
      -f target/stm32f7x.cfg \
      -c "program unit-test.elf verify" \
      -c "arm semihosting enable" \
      -c "arm semihosting_cmdline unit-test" \
      -c "reset halt" \
      -c "resume"
```

The `reset halt` and `resume` pair is used instead of `reset`, since an
early semihosting call may halt the core while OpenOCD is still in the reset
procedure, and remain unserviced. Between consecutive tests, CTest waits for
the USB connection of the probe to settle
(`XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS`, 2 seconds by default).

## SVD

For debugging, the `STM32F767.svd` file is in the `svd` folder of the
`@micro-os-plus/device-stm32f767zit6-cubemx` package.
