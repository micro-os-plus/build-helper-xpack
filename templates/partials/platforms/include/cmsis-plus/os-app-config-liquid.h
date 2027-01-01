// ----------------------------------------------------------------------------
// DO NOT EDIT!  Automatically generated from template file:
// {{fromFilePath}}
// ----------------------------------------------------------------------------

#ifndef CMSIS_PLUS_RTOS_OS_APP_CONFIG_H_
#define CMSIS_PLUS_RTOS_OS_APP_CONFIG_H_

#include "cmsis-plus/platform.h"

// ----------------------------------------------------------------------------

// The RTOS configuration common to all the tests which link the RTOS as an
// objects library, compiled once, with this header; those tests must not have
// a header with the same name. The tests which need another configuration
// link `micro-os-plus::iii-rtos`, whose sources are compiled for each test,
// and have their own header, which precedes this one. The test of the POSIX
// layer only adds a macro which the RTOS does not check, in a header which
// includes this one.

#define OS_INTEGER_SYSTICK_FREQUENCY_HZ (1000)

// The longest delay, in ticks, that a thread may suffer without failing a
// test. On a physical board the delays are short, so the value is strict;
// on QEMU, and on a host, a tick can be delayed or can come twice in a
// row when the host is loaded, so the value is larger. The tests derive
// their upper bounds and their timeouts from it; the lower bounds and the
// checks of the order of the events are not affected.
#if !defined(OS_INTEGER_TEST_STALL_TICKS)
#if defined(MICRO_OS_PLUS_DEVICE_QEMU_CORTEXM) || defined(__APPLE__) \
    || defined(__linux__)
#define OS_INTEGER_TEST_STALL_TICKS (10)
#else
#define OS_INTEGER_TEST_STALL_TICKS (3)
#endif
#endif // !defined(OS_INTEGER_TEST_STALL_TICKS)

// The ticks that the tests add to the delays and to the timeouts which give
// a thread the time to do something. Zero on a physical board, so that the
// timings are those written in the tests; the limits which are strict only
// there also depend on it.
#if !defined(OS_INTEGER_TEST_EXTRA_TICKS)
#if defined(MICRO_OS_PLUS_DEVICE_QEMU_CORTEXM) || defined(__APPLE__) \
    || defined(__linux__)
#define OS_INTEGER_TEST_EXTRA_TICKS (10)
#else
#define OS_INTEGER_TEST_EXTRA_TICKS (0)
#endif
#endif // !defined(OS_INTEGER_TEST_EXTRA_TICKS)

// Cortex-M.
#if defined(__ARM_ARCH_PROFILE) && (__ARM_ARCH_PROFILE == 'M')

// With 4 bits NVIC, there are 16 levels, 0 = highest, 15 = lowest

// Mainline (v7-M, v7E-M, v8-M Main, v8.1-M) has BASEPRI.
#if (__ARM_ARCH_ISA_THUMB == 2)
// Disable all interrupts from 15 to 4, keep 3-2-1 enabled
#define OS_INTEGER_RTOS_CRITICAL_SECTION_INTERRUPT_PRIORITY (4)
#endif // (__ARM_ARCH_ISA_THUMB == 2)

#define OS_INTEGER_RTOS_MAIN_STACK_SIZE_BYTES (4000)

#define OS_INTEGER_RTOS_DYNAMIC_MEMORY_SIZE_BYTES (14 * 1024)

// #define OS_EXCLUDE_DYNAMIC_MEMORY_ALLOCATIONS

#define OS_INTEGER_RTOS_ALLOC_THREAD_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_CONDITION_VARIABLE_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_EVENT_FLAGS_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_MEMORY_POOL_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_MESSAGE_QUEUE_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_MUTEX_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_SEMAPHORE_POOL_SIZE (3)
#define OS_INTEGER_RTOS_ALLOC_TIMER_POOL_SIZE (3)

#if defined(OS_USE_TRACE_SEGGER_RTT)
#define OS_EXCLUDE_RTOS_IDLE_SLEEP (1)
#endif

#elif defined(__APPLE__) || defined(__linux__)

#define OS_INCLUDE_LIBUCONTEXT

#define OS_INTEGER_RTOS_MAIN_STACK_SIZE_BYTES \
  (4 * os::rtos::port::stack::default_size_bytes)

#endif // architecture

#define OS_INCLUDE_RTOS_STATISTICS_THREAD_CONTEXT_SWITCHES (1)
#define OS_INCLUDE_RTOS_STATISTICS_THREAD_CPU_CYCLES (1)

// Explicitly disabled, to check that `(false)` does not enable it.
#define OS_BOOL_RTOS_THREAD_IDLE_PRIORITY_BELOW_IDLE (false)

// ----------------------------------------------------------------------------

#if defined(USE_FREERTOS)

// Request the inclusion of a custom implementations.
#define OS_USE_RTOS_PORT_SCHEDULER (1)

#if 1
#define OS_USE_RTOS_PORT_TIMER (1)
#define OS_USE_RTOS_PORT_CLOCK_SYSTICK_WAIT_FOR (1)
#define OS_USE_RTOS_PORT_MUTEX (1)
#define OS_USE_RTOS_PORT_SEMAPHORE (1)
#define OS_USE_RTOS_PORT_MESSAGE_QUEUE (1)
#define OS_USE_RTOS_PORT_EVENT_FLAGS (1)
#endif

#endif // defined(USE_FREERTOS)

// ----------------------------------------------------------------------------

#if defined(DEBUG)

// #define OS_TRACE_RTOS_CLOCKS
// #define OS_TRACE_RTOS_CONDVAR
// #define OS_TRACE_RTOS_EVFLAGS
// #define OS_TRACE_RTOS_MEMPOOL
// #define OS_TRACE_RTOS_MQUEUE
// #define OS_TRACE_RTOS_MUTEX
#define OS_TRACE_RTOS_RTC_TICK
// #define OS_TRACE_RTOS_SCHEDULER
// #define OS_TRACE_RTOS_SEMAPHORE
// #define OS_TRACE_RTOS_SYSCLOCK_TICK
// #define OS_TRACE_RTOS_THREAD
// #define OS_TRACE_RTOS_THREAD_FLAGS
// #define OS_TRACE_RTOS_TIMER

#define OS_TRACE_LIBC_MALLOC
#define OS_TRACE_LIBC_ATEXIT
// #define OS_TRACE_LIBCPP_OPERATOR_NEW
// #define OS_TRACE_LIBCPP_MEMORY_RESOURCE

// Too verbose for semihosting; on Cortex-M only with the RTT trace.
#if !(defined(__ARM_ARCH_PROFILE) && (__ARM_ARCH_PROFILE == 'M')) \
    || defined(OS_USE_TRACE_SEGGER_RTT)
// #define OS_TRACE_RTOS_LISTS
// #define OS_TRACE_RTOS_LISTS_CLOCKS
// #define OS_TRACE_RTOS_THREAD_CONTEXT
#endif

// #define OS_TRACE_POSIX_IO_DEVICE
// #define OS_TRACE_POSIX_IO_CHAR_DEVICE
// #define OS_TRACE_POSIX_IO_BLOCK_DEVICE
// #define OS_TRACE_POSIX_IO_BLOCK_DEVICE_PARTITION
// #define OS_TRACE_POSIX_IO_DIRECTORY
// #define OS_TRACE_POSIX_IO_FILE
// #define OS_TRACE_POSIX_IO_FILE_DESCRIPTORS_MANAGER
// #define OS_TRACE_POSIX_IO_FILE_SYSTEM
// #define OS_TRACE_POSIX_IO_IO
// #define OS_TRACE_POSIX_IO_NET_INTERFACE
// #define OS_TRACE_POSIX_IO_NET_STACK
// #define OS_TRACE_POSIX_IO_SOCKET
// #define OS_TRACE_POSIX_IO_TTY
// #define OS_TRACE_POSIX_IO_CHAN_FATFS

#endif // defined(DEBUG)

// ----------------------------------------------------------------------------

#define OS_ENABLE_INSTRUMENTATION_SCHEDULER
#define OS_ENABLE_INSTRUMENTATION_THREAD
#define OS_ENABLE_INSTRUMENTATION_MUTEX
#define OS_ENABLE_INSTRUMENTATION_SEMAPHORE
#define OS_ENABLE_INSTRUMENTATION_MESSAGE_QUEUE
#define OS_ENABLE_INSTRUMENTATION_MEMORY_POOL
#define OS_ENABLE_INSTRUMENTATION_EVENT_FLAGS
#define OS_ENABLE_INSTRUMENTATION_CLOCK
#define OS_ENABLE_INSTRUMENTATION_CONDITION_VARIABLE
#define OS_ENABLE_INSTRUMENTATION_TIMER
#define OS_ENABLE_INSTRUMENTATION_POSIX_IO

#define OS_INCLUDE_INSTRUMENTATION_EXTRA_VALUES

// ----------------------------------------------------------------------------

// Chan FatFS buffer size.
#define FF_MAX_SS (4096)

// ----------------------------------------------------------------------------

#endif /* CMSIS_PLUS_RTOS_OS_APP_CONFIG_H_ */
