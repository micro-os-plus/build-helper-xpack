/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 */

MEMORY
{
    RAM (xrw)      : ORIGIN = 0x20000000, LENGTH = 512K
    FLASH (rx)      : ORIGIN = 0x8000000, LENGTH = 2048K
}

/* The interrupt vectors are at the start of the flash. */
REGION_ALIAS ("VECTORS", FLASH)
