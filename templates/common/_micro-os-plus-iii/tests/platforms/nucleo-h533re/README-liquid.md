# platforms/nucleo-h533re

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M33 tests to run on the ST
NUCLEO-H533RE board (STM32H533RET6), without the STM32CubeMX generated code,
the HAL, or the BSP.

The device definitions (the interrupt vectors, the system clock,
`<cmsis_device.h>`, and the linker scripts) are in the `devices/stm32h533re`
folder of the tests (CMake target `micro-os-plus::iii-device-stm32h533re`);
from the `@micro-os-plus/device-stm32h533ret6-cubemx` package only the CMSIS
headers are used, via the `micro-os-plus::device-stm32h533ret6-cubemx-cmsis`
library.

The platforms with the STM32CubeMX code and the HAL are
`nucleo-h533re-cubemx` and `nucleo-h533re-cubemx-startup`.

The code is compiled for the FPU of the Cortex-M33 (`-mcpu=cortex-m33` and
`-mfloat-abi=hard`).

## Prerequisites

- [NUCLEO-H533RE](https://www.st.com/en/evaluation-tools/nucleo-h533re.html),
  with the on-board STLINK-V3EC probe
- the ST fork of OpenOCD

The upstream OpenOCD does not yet support the STM32H5 family (see
<https://review.openocd.org/c/openocd/+/9913>), so the tests use the
[ST fork of OpenOCD](https://github.com/STMicroelectronics/OpenOCD),
expected in `~/.local/st-openocd`, with the scripts in
`~/.local/st-openocd/openocd/scripts`; another location can be set with the
`XPACK_ST_OPENOCD_FOLDER` CMake variable. The ST fork uses the older syntax
of the port commands (`gdb_port disabled`, not `gdb port disabled`).

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-nucleo-h533re`, defined in
`CMakeLists.txt`, which is generated from `xcdl-library.jsonc` by the
`xcdl-export` action; the tests link it by its generic name,
`micro-os-plus::platform`, defined in `cmake/libraries-aliases.cmake`.
It is not archived in a static library, since some of its sources override
weak definitions (the startup hooks and the exception handlers), which the
linker does not take from a library.

To shorten the builds, its sources, and those of the device and of the
architecture, are also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-nucleo-h533re-objects-library`, with the generic
name `micro-os-plus::platform-objects-library`. It is compiled with the common
`<cmsis-plus/os-app-config.h>`, so the tests which have their own
(`mutex-stress` and `cmsis-os-validator`) link `micro-os-plus::platform`,
which compiles the sources again for each of them.

It defines the `MICRO_OS_PLUS_PLATFORM_NUCLEO_H533RE` macro.

It links `micro-os-plus::iii-device-stm32h533re`, the device, which also
brings `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port.

The compiler and linker options of the tests are set in
`cmake/common-options-library.cmake`; the linker scripts are passed by the
libraries listed in the dependencies of the platform.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`,
  `<nucleo-h533re/led-green.h>`, `<test-tiny-usart.h>`, and
  `<nucleo-h533re/tiny-usart.h>`
- `devices/stm32h533re/include` (via the device library), with
  `<cmsis_device.h>` and `<stm32h533re/system-clock.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` hook, which
  brings the system clock up to 250 MHz (`device::system_clock`), and the
  `os_startup_initialize_hardware()` hook, which stores the clock frequency
  in `SystemCoreClock` (`SystemCoreClockUpdate()`) and turns the LED on; it
  also defines the `activity_led` (`platform::led_green`).
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (LD2, PA5), implemented directly on the CMSIS registers.

The instruction cache (ICACHE) is left disabled.

The sources of the device are described in `devices/stm32h533re/README.md`.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x0800_0000-0x0807_FFFF (512 KB)
- RAM: 0x2000_0000-0x2004_3FFF (272 KB)
- stack: 0x2004_4000 (top of `RAM`)

The main stack (3 KB) is at the top of `RAM`; the free store is between the
end of the static data and the main stack.

The memory map is in `devices/stm32h533re/linker-scripts/mem.ld`;
the sections are in `linker-scripts/sections-flash.ld`, in the Cortex-M
architecture package.

## OpenOCD invocation

The tests are run by CTest, with `add_openocd_test()`
(`cmake/common-functions.cmake`); the arguments are in
`cmake/artefacts.cmake`. To run a test manually, from the `tests` folder,
program it and run it with semihosting:

```sh
~/.local/st-openocd/bin/openocd \
      -s ~/.local/st-openocd/openocd/scripts \
      -c "gdb_port disabled" \
      -c "tcl_port disabled" \
      -c "telnet_port disabled" \
      -f interface/stlink-dap.cfg \
      -f target/stm32h5x.cfg \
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

The test sends a few lines of text through `USART2` at 115200 baud (8 data
bits, no parity, one stop bit), with the minimal `platform::tiny_usart` driver
(`open()`, `write()`, and `close()`, by polling, directly on the CMSIS
registers). The transmitter is PA2, which the board routes to the virtual COM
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

For debugging, the `STM32H533.svd` file is in the `svd` folder of the
`@micro-os-plus/device-stm32h533ret6-cubemx` package.
