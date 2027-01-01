# platforms/nucleo-f767zi

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M7 tests to run on the ST
NUCLEO-F767ZI board (STM32F767ZIT6), without the STM32CubeMX generated code,
the HAL, or the BSP.

The device definitions (the interrupt vectors, the system clock,
`<cmsis_device.h>`, and the linker scripts) are in the `devices/stm32f767zi`
folder of the tests (CMake target `micro-os-plus::iii-device-stm32f767zi`);
from the `@micro-os-plus/device-stm32f767zit6-cubemx` package only the CMSIS
headers are used, via the `micro-os-plus::device-stm32f767zit6-cubemx-cmsis`
library.

The platforms with the STM32CubeMX code and the HAL are
`nucleo-f767zi-cubemx` and `nucleo-f767zi-cubemx-startup`.

The code is compiled for the FPU of the Cortex-M7 (`-mcpu=cortex-m7` and
`-mfloat-abi=hard`).

## Prerequisites

- [NUCLEO-F767ZI](https://www.st.com/en/evaluation-tools/nucleo-f767zi.html),
  with the on-board ST-LINK/V2-1 probe
- OpenOCD (`@xpack-dev-tools/openocd`, installed by `xpm`)

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-nucleo-f767zi`, defined in
`CMakeLists.txt`, which is generated from `xcdl-library.jsonc` by the
`xcdl-export` action; the tests link it by its generic name,
`micro-os-plus::platform`, defined in `cmake/libraries-aliases.cmake`.
It is not archived in a static library, since some of its sources override
weak definitions (the startup hooks and the exception handlers), which the
linker does not take from a library.

To shorten the builds, its sources, and those of the device and of the
architecture, are also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-nucleo-f767zi-objects-library`, with the generic
name `micro-os-plus::platform-objects-library`. It is compiled with the common
`<cmsis-plus/os-app-config.h>`, so the tests which have their own
(`mutex-stress` and `cmsis-os-validator`) link `micro-os-plus::platform`,
which compiles the sources again for each of them.

It defines the `MICRO_OS_PLUS_PLATFORM_NUCLEO_F767ZI` macro.

It links `micro-os-plus::iii-device-stm32f767zi`, the device, which also
brings `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port.

The compiler and linker options of the tests are set in
`cmake/common-options-library.cmake`; the linker scripts are passed by the
libraries listed in the dependencies of the platform.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`,
  `<nucleo-f767zi/led-green.h>`, `<test-tiny-usart.h>`, and
  `<nucleo-f767zi/tiny-usart.h>`
- `devices/stm32f767zi/include` (via the device library), with
  `<cmsis_device.h>` and `<stm32f767zi/system-clock.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` hook, which
  brings the system clock up to 216 MHz (`device::system_clock`), and the
  `os_startup_initialize_hardware()` hook, which stores the clock frequency
  in `SystemCoreClock` (`SystemCoreClockUpdate()`) and turns the LED on; it
  also defines the `activity_led` (`platform::led_green`).
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (LD1, PB0), implemented directly on the CMSIS registers.

The sources of the device are described in `devices/stm32f767zi/README.md`.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x0800_0000-0x081F_FFFF (2 MB)
- RAM: 0x2000_0000-0x2007_FFFF (512 KB, the DTCM, SRAM1, and SRAM2)
- stack: 0x2008_0000 (top of `RAM`)

The main stack (3 KB) is at the top of `RAM`; the free store is between the
end of the static data and the main stack.

The memory map is in `devices/stm32f767zi/linker-scripts/mem.ld`;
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
      -f target/stm32f7x.cfg \
      -c "program build/<configuration>/unit-cpp-api-test.elf verify" \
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

For debugging, the `STM32F767.svd` file is in the `svd` folder of the
`@micro-os-plus/device-stm32f767zit6-cubemx` package.
