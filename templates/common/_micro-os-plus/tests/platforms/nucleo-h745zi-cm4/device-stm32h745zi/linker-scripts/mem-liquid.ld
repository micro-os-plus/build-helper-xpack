/* 
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * The STM32H745xx memory map, for the Cortex-M4 core: the second 1 MB flash bank
 * and the 288 KB of D2 domain SRAM.
 * The memory sections are defined in the `startup` package.
 */
MEMORY
{
  RAM (xrw)  : ORIGIN = 0x10000000, LENGTH = 288K
  FLASH (rx) : ORIGIN = 0x08100000, LENGTH = 1024K
}
