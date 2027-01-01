# platforms/nucleo-h745zi-cm4

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M4 tests to run on the Cortex-M4 core
of the ST NUCLEO-H745ZI-Q board (STM32H745ZIT6), without the STM32CubeMX
generated code, the HAL, or the BSP.

The device definitions (the interrupt vectors, the system clock,
`<cmsis_device.h>`, and the linker scripts) are in the
`devices/stm32h745zi-cm4` folder of the tests (CMake target
`micro-os-plus::iii-device-stm32h745zi-cm4`); from the
`@micro-os-plus/device-stm32h745zit6-cubemx` package only the CMSIS headers
are used, via the `micro-os-plus::device-stm32h745zit6-cubemx-cm4-cmsis`
library.

The platforms with the STM32CubeMX code and the HAL are
`nucleo-h745zi-cm4-cubemx` and `nucleo-h745zi-cm4-cubemx-startup`.

The code is compiled for the FPU of the Cortex-M4 (`-mcpu=cortex-m4` and
`-mfloat-abi=hard`).

## Prerequisites

- [NUCLEO-H745ZI-Q](https://www.st.com/en/evaluation-tools/nucleo-h745zi-q.html),
  with the on-board STLINK-V3E probe
- OpenOCD (`@xpack-dev-tools/openocd`, installed by `xpm`)

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-nucleo-h745zi-cm4`, defined in
`CMakeLists.txt`, which is generated from `xcdl-library.jsonc` by the
`xcdl-export` action; the tests link it by its generic name,
`micro-os-plus::platform`, defined in `cmake/libraries-aliases.cmake`.
It is not archived in a static library, since some of its sources override
weak definitions (the startup hooks and the exception handlers), which the
linker does not take from a library.

To shorten the builds, its sources, and those of the device and of the
architecture, are also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-nucleo-h745zi-cm4-objects-library`, with the
generic name `micro-os-plus::platform-objects-library`. It is compiled with
the common `<cmsis-plus/os-app-config.h>`, so the tests which have their own
(`mutex-stress` and `cmsis-os-validator`) link `micro-os-plus::platform`,
which compiles the sources again for each of them.

It defines the `MICRO_OS_PLUS_PLATFORM_NUCLEO_H745ZI_CM4` macro.

It links `micro-os-plus::iii-device-stm32h745zi-cm4`, the device, which also
brings `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port.

The compiler and linker options of the tests are set in
`cmake/common-options-library.cmake`; the linker scripts are passed by the
libraries listed in the dependencies of the platform.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`,
  `<nucleo-h745zi-cm4/led-green.h>`, `<test-tiny-usart.h>`, and
  `<nucleo-h745zi-cm4/tiny-usart.h>`
- `devices/stm32h745zi-cm4/include` (via the device library), with
  `<cmsis_device.h>` and `<stm32h745zi/system-clock.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` hook, which
  brings the system clock up to 200 MHz, unless the Cortex-M7 core already
  did it (`device::system_clock`), and the
  `os_startup_initialize_hardware()` hook, which stores the clock frequency
  in `SystemCoreClock` (`SystemCoreClockUpdate()`) and turns the LED on; it
  also defines the `activity_led` (`platform::led_green`).
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (LD1, PB0), implemented directly on the CMSIS registers.

The sources of the device are described in `devices/stm32h745zi-cm4/README.md`.

## Dual-core device

The STM32H745 has two cores. The `nucleo-h745zi-cm4*` platforms build the
Cortex-M4 image, which runs from the second flash bank (`0x0810_0000`) and
the D2 domain SRAM (`0x1000_0000`).

The tests enable both flash banks and both cores (`set DUAL_BANK 1`,
`set DUAL_CORE 1`), halt both cores, and select the Cortex-M4 core
(`stm32h7x.cpu1`), which is the only one reset (with `vectreset`, which does
not reset the system) and resumed. Without these, OpenOCD attaches to the
Cortex-M7 core, and the output seen is that of the firmware in the first
flash bank, not of the test. The Cortex-M7 core remains halted during the
test, so the test must not wait for the Cortex-M7 core to release it.

## Clock

The clock tree is shared by both cores, and STM32CubeMX generates its
configuration only for the Cortex-M7 core. Since the Cortex-M7 core remains
halted, `device::system_clock` (`devices/stm32h745zi-cm4/src/system-clock.cpp`)
configures the same clock tree as the Cortex-M7 core (HSE in bypass mode,
PLL1 at 400 MHz) and runs the Cortex-M4 core at the 200 MHz AHB clock, its
maximum; without it, the core would stay at the 64 MHz reset clock (HSI).
The configuration is skipped when the Cortex-M7 core has already switched
SYSCLK to PLL1. See also the "Clock of the Cortex-M4 core" section of the
`README-CUBEMX.md` file of the `@micro-os-plus/device-stm32h745zit6-cubemx`
package.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x0810_0000-0x081F_FFFF (1 MB, the second bank)
- RAM: 0x1000_0000-0x1004_7FFF (288 KB, the D2 domain SRAM)
- stack: 0x1004_8000 (top of `RAM`)

The main stack (3 KB) is at the top of `RAM`; the free store is between the
end of the static data and the main stack.

The memory map is in `devices/stm32h745zi-cm4/linker-scripts/mem.ld`;
the sections are in `linker-scripts/sections-flash.ld`, in the Cortex-M
architecture package.

## OpenOCD invocation

The tests are run by CTest, with `add_openocd_test()`
(`cmake/common-functions.cmake`); the arguments are in
`cmake/artefacts.cmake`. To run a test manually, from the `tests` folder,
program it and run it with semihosting:

```sh
openocd \
      -c "gdb port disabled" \
      -c "tcl port disabled" \
      -c "telnet port disabled" \
      -f interface/stlink-dap.cfg \
      -c "set DUAL_BANK 1" \
      -c "set DUAL_CORE 1" \
      -f target/stm32h7x.cfg \
      -c "program build/<configuration>/unit-cpp-api-test.elf verify" \
      -c "targets stm32h7x.cpu0" \
      -c "halt" \
      -c "targets stm32h7x.cpu1" \
      -c "halt" \
      -c "cortex_m reset_config vectreset" \
      -c "arm semihosting enable" \
      -c "arm semihosting_cmdline unit-cpp-api-test" \
      -c "reset halt" \
      -c "resume"
```

The `reset halt` and `resume` pair is used instead of `reset`, since an
early semihosting call may halt the core while OpenOCD is still in the reset
procedure, and remain unserviced. Between consecutive tests, CTest waits for
the USB connection of the probe to settle
(`XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS`, 2 seconds by default).

## USART test

The `tiny-usart` test (`tiny-usart-test`) is enabled by default, since it needs
no wiring; to disable it, configure the build with
`-D XPACK_ENABLE_TINY_USART_TEST=OFF`.

The test sends a few lines of text through `USART3` at 115200 baud (8 data
bits, no parity, one stop bit), with the minimal `platform::tiny_usart` driver
(`open()`, `write()`, and `close()`, by polling, directly on the CMSIS
registers). The transmitter is PD8, which the board routes to the virtual COM
port of the on-board ST-LINK, so no wiring is needed, only the USB cable used
to program the board. If the solder bridges between the USART and the
ST-LINK were opened, the connection is lost.

There is only one virtual COM port, shared by the two cores; the driver does
not arbitrate the access, so only one core may use it at a time.

The test does not check the characters sent; to see them, connect a terminal
program to the virtual COM port before running the test.

On macOS, the port is a `/dev/cu.usbmodem*` device (use the `cu.` form, not
the `tty.` one). To find it:

```sh
ls /dev/cu.usbmodem*
```

A graphical terminal program, such as
[CoolTerm](https://freeware.the-meiers.org/), can be used. In its Options
dialogue, select the `cu.usbmodem*` port, 115200 baud, 8 data bits, no
parity, one stop bit, and no flow control, then click Connect before running
the test.

Only one program can use the port at a time; click Disconnect (or quit the
program) when finished, otherwise the next program may find the port busy.

The driver uses no interrupts, no DMA, and no buffers, and cannot receive.

## SVD

For debugging, the `STM32H745_CM4.svd` file is in the `svd` folder of the
`@micro-os-plus/device-stm32h745zit6-cubemx` package.
