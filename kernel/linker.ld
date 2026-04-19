ENTRY(_start)

SECTIONS {
  . = 0x200000;

  .text : {
    *(.text*)
  }

  .rodata : {
    *(.rodata*)
  }

  .data : {
    *(.data*)
  }

  .bss : {
    *(.bss*)
    *(COMMON)
  }

  /DISCARD/ : {
    *(.eh_frame*)
    *(.note*)
    *(.comment*)
    *(.gnu*)
  }
}
