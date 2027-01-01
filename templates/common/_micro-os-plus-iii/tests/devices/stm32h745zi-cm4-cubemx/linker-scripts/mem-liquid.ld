/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 */

MEMORY
{
    /* The Cortex-M4 image runs from the D2 domain SRAM (SRAM1-3) and from
       the second flash bank. */
    RAM (xrw)  : ORIGIN = 0x10000000, LENGTH = 288K
    FLASH (rx) : ORIGIN = 0x08100000, LENGTH = 1024K
}

/* The interrupt vectors are at the start of the flash. */
REGION_ALIAS ("VECTORS", FLASH)
