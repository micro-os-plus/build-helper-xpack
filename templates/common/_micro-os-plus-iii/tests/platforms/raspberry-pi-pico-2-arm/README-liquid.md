# platforms/raspberry-pi-pico-2-arm

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M33 tests to run on the Raspberry Pi
Pico 2 board (the Arm cores of the RP2350), without the Pico SDK libraries.

The device definitions (the interrupt vectors, the image definition block
required by the boot ROM, the system clock, `<cmsis_device.h>`, and the
linker script with the sections) are in the
`@micro-os-plus/micro-os-plus-iii-devices-raspberrypi` package (CMake target
`micro-os-plus::iii-device-raspberrypi-rp2350-arm`); from the Pico SDK only
the header files are used (the CMSIS headers, the register definitions, and
the definitions of the boot ROM blocks).

For the same tests with the Pico SDK libraries, see
`raspberry-pi-pico-2-arm-sdk`.

The code is compiled for the FPU of the Cortex-M33 (`-mcpu=cortex-m33` and
`-mfloat-abi=hard`).

## Prerequisites

- [Raspberry Pi Pico 2 or Pico 2 with headers](https://www.raspberrypi.com/documentation/microcontrollers/pico-series.html#pico2)
- [Raspberry Pi Debug Probe](https://www.raspberrypi.com/products/debug-probe/)

The **Pico 2 with headers** has a small 3 pin connector soldered, which can
be directly connected to the Debug Probe, without any custom wiring.

The **Debug Probe** is a cheap SWD (Serial Wire Debug) probe, implementing
CMSIS-DAP; for best results, this probe requires a recent OpenOCD (>= 0.12),
the current Raspberry OpenOCD fork (0.11.x) is too verbose for the use with
semihosting.

An alternate setup can be a pair of Pico's (preferably the initial model,
without the debug connector soldered) and some custom wiring, with one Pico
running the [Picoprobe](https://github.com/raspberrypi/picoprobe) firmware.

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-raspberry-pi-pico-2-arm`, defined in
`CMakeLists.txt`, which is generated from `xcdl-library.jsonc` by the
`xcdl-export` action; the tests link it by its generic name,
`micro-os-plus::platform`, defined in `cmake/libraries-aliases.cmake`.
It is not archived in a static library, since some of its sources override
weak definitions (the startup hooks and the exception handlers), which the
linker does not take from a library.

To shorten the builds, its sources, and those of the device and of the
architecture, are also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-raspberry-pi-pico-2-arm-objects-library`, with
the generic name `micro-os-plus::platform-objects-library`. It is compiled
with the common `<cmsis-plus/os-app-config.h>`, so the tests which have their
own (`mutex-stress` and `cmsis-os-validator`) link `micro-os-plus::platform`,
which compiles the sources again for each of them.

It defines the following macros:

- `MICRO_OS_PLUS_PLATFORM_RASPBERRY_PI_PICO_2_ARM`, which identifies the platform
- `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM`, which selects the device in
  `<cmsis_device.h>`
- `PICO_RP2350A=1`, the variant of the RP2350 used by this board, tested by the
  headers of the Pico SDK

It links `micro-os-plus::iii-device-raspberrypi-rp2350-arm`, the device,
which also brings `micro-os-plus::iii-architecture-cortexm`, the Cortex-M
port.

The compiler and linker options of the tests are set in
`cmake/common-options-library.cmake`; the linker scripts are passed by the
platform library, and by those listed in its dependencies.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`, and
  `<raspberry-pi-pico-2-arm/led-green.h>`, `<test-tiny-usart.h>`, and
  `<raspberry-pi-pico-2-arm/tiny-usart.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` hook, which
  brings the system clock up to 150 MHz (the device system clock driver),
  and the `os_startup_initialize_hardware()` hook, which stores the clock
  frequency in `SystemCoreClock` (`SystemCoreClockUpdate()`) and turns the
  LED on; it also defines the `activity_led` (`platform::led_green`).
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (GPIO25), implemented directly on the RP2350 CMSIS registers.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x1000_0000-0x103F_FFFF (4 MB); the vectors table starts at
  0x1000_0000, followed by the image definition block, which the boot ROM
  searches in the first 4 KB
- RAM: 0x2000_0000-0x2007_FFFF (512 KB), for the data and the heap
- SCRATCH_X and SCRATCH_Y: 0x2008_0000-0x2008_1FFF (8 KB), for the main
  (interrupts) stack
- stack: 0x2008_2000 (top of `SCRATCH_Y`)

The memory map is in `linker-scripts/mem.ld`; the sections are in
`linker-scripts/rp2350-arm/sections-flash.ld` of the device package.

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
      -c "set USE_CORE 0" \
      -f interface/cmsis-dap.cfg \
      -c "adapter speed 5000" \
      -f target/rp2350.cfg \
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

## Eclipse OpenOCD launcher

To debug a test in Eclipse, create a GDB OpenOCD Debugging launcher, with:

- the **Main** tab:
  - C/C++ Application: the absolute path to the ELF file
- the **Debugger** tab:
  - OpenOCD Setup, Executable path: the absolute path to `openocd`
  - OpenOCD Setup, Config options: `-f "interface/cmsis-dap.cfg"`,
    `-c "adapter speed 5000"`, and `-f "target/rp2350.cfg"`
  - GDB Client Setup, Executable path: the absolute path to
    `arm-none-eabi-gdb`
  - GDB Client Setup, Commands: `set mem inaccessible-by-default off` and
    `set remotetimeout 4000`
- the **Startup** tab:
  - Initialization commands: `monitor arm semihosting_cmdline unit-cpp-api-test`
  - Set breakpoint at: `_start`

## USART test

The `tiny-usart` test (`tiny-usart-test`) is disabled by default; to enable it,
configure the build with `-D XPACK_ENABLE_TINY_USART_TEST=ON`.

The test sends a few lines of text through `UART0` at 115200 baud (8 data
bits, no parity, one stop bit), with the minimal `platform::tiny_usart` driver
(`open()`, `write()`, and `close()`, by polling, directly on the RP2350 CMSIS registers).
The transmitter is GPIO0, the pin that the Raspberry Pi Debug Probe expects on
its UART connector (the receiver of the probe is wired to GPIO0, the
transmitter of the probe to GPIO1, and the grounds are connected; the single
3 pin debug connector of the Pico H carries only SWD).

The test does not check the characters sent; to see them, connect a terminal
program to the serial port of the probe before running the test.

On macOS, the port of the probe is a `/dev/cu.usbmodem*` device (use the
`cu.` form, not the `tty.` one). To find it:

```sh
ls /dev/cu.usbmodem*
```

A graphical terminal program, such as
[CoolTerm](https://freeware.the-meiers.org/), can be used. In its Options
dialogue, select the `cu.usbmodem*` port, 115200 baud, 8 data bits, no
parity, one stop bit, and no flow control, then click Connect before running
the test.

Only one program can use the port at a time; click Disconnect (or quit the
program) when finished, otherwise the next program, or the next run of the
test, may find the port busy.

The driver uses no interrupts, no DMA, and no buffers, and cannot receive.

## Links

- [Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/)
