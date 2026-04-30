MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 256K
    RAM   (rwx): ORIGIN = 0x20000000, LENGTH = 64K
}

/* =========================
   NAMED FLASH REGION
   ========================= */
MY_FLASH_START = ORIGIN(FLASH);
MY_FLASH_SIZE  = 0x10000;              /* 64 KB reserved */
MY_FLASH_END   = MY_FLASH_START + MY_FLASH_SIZE;

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .my_flash :
    {
        . = ALIGN(4);
        _my_flash_start = .;

        KEEP(*(.my_flash))   /* data placed here from C */

        . = . + MY_FLASH_SIZE;
        _my_flash_end = .;
    } > FLASH

    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
    } > FLASH

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
    } > FLASH

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > RAM
}