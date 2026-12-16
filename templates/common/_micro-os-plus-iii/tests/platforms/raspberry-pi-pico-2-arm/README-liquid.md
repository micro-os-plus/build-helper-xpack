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

The platform is the CMake interface library `micro-os-plus::platform`
(target `micro-os-plus-platform-interface`), defined in `CMakeLists.txt`.
Its sources are compiled with each test, not archived in a static library,
since some of them override weak definitions (the startup hooks and the
exception handlers), which the linker does not take from a library.

It defines the `MICRO_OS_PLUS_PLATFORM_RASPBERRY_PI_PICO_2_ARM` macro, and
links:

- `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port
  (`micro-os-plus::iii-cortexm`)
- `micro-os-plus::iii-device-raspberrypi-rp2350-arm`, the device

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/platform.h>` and
  `<raspberry-pi-pico-2-arm/led-green.h>`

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
`cmake/artefacts.cmake`. To run a test manually, program it and run it with
semihosting:

```sh
openocd \
      -c "gdb port disabled" \
      -c "tcl port disabled" \
      -c "telnet port disabled" \
      -c "set USE_CORE 0" \
      -f interface/cmsis-dap.cfg \
      -c "adapter speed 5000" \
      -f target/rp2350.cfg \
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
  - Initialization commands: `monitor arm semihosting_cmdline unit-test`
  - Set breakpoint at: `_start`

## Links

- [Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/)
