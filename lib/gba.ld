/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * Linker script of a Game Boy Advance cartridge program.
 *
 *   ROM    0x08000000  code, read-only data, and the load images of the
 *                      RAM sections
 *   IWRAM  0x03000000  .iwram (fast ARM code and data), .data, .bss, and
 *                      the stacks at the top
 *   EWRAM  0x02000000  .ewram, .sbss (EWRAM_BSS), and the heap
 */
OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY {
  rom   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
  iwram (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
  ewram (rwx) : ORIGIN = 0x02000000, LENGTH = 256K
}

/* The BIOS uses 0x03007F00 to 0x03007FFF. The stacks go down from
 * there: IRQ and supervisor stacks get 0x100 bytes together, the system
 * (program) stack gets the rest of IWRAM. */
__sp_svc = 0x03007FE0;
__sp_irq = 0x03007FA0;
__sp_usr = 0x03007F00;
/* The smallest program stack that the link permits. */
__stack_min = DEFINED(__stack_min) ? __stack_min : 0x1000;

SECTIONS {
  .crt0 : { KEEP(*(.crt0)) } > rom

  .text : {
    *(.text.unlikely .text.unlikely.*)
    *(.text.startup .text.startup.*)
    *(.text .text.* .gnu.linkonce.t.*)
    *(.glue_7 .glue_7t .vfp11_veneer .v4_bx)
  } > rom

  .rodata : {
    *(.rodata .rodata.* .gnu.linkonce.r.*)
    . = ALIGN(4);
  } > rom

  .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > rom
  .ARM.exidx : {
    PROVIDE_HIDDEN(__exidx_start = .);
    *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    PROVIDE_HIDDEN(__exidx_end = .);
  } > rom

  /* The preinit array comes just before the init array: picolibc runs
   * them both with one loop. */
  .init_array : {
    . = ALIGN(4);
    PROVIDE_HIDDEN(__bothinit_array_start = .);
    PROVIDE_HIDDEN(__preinit_array_start = .);
    KEEP(*(.preinit_array))
    PROVIDE_HIDDEN(__preinit_array_end = .);
    PROVIDE_HIDDEN(__init_array_start = .);
    KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
    KEEP(*(.init_array .ctors))
    PROVIDE_HIDDEN(__init_array_end = .);
    PROVIDE_HIDDEN(__bothinit_array_end = .);
  } > rom

  .fini_array : {
    . = ALIGN(4);
    PROVIDE_HIDDEN(__fini_array_start = .);
    KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
    KEEP(*(.fini_array .dtors))
    PROVIDE_HIDDEN(__fini_array_end = .);
    . = ALIGN(4);
  } > rom

  /* IWRAM: code and data that the start code copies from ROM. */
  .iwram : ALIGN(4) {
    __iwram_start = .;
    *(.iwram .iwram.* .iwram_code .iwram_data .iwram_data.*)
    . = ALIGN(4);
    __iwram_end = .;
  } > iwram AT > rom
  __iwram_lma = LOADADDR(.iwram);

  .data : ALIGN(4) {
    __data_start = .;
    *(.data .data.* .gnu.linkonce.d.*)
    . = ALIGN(4);
    __data_end = .;
  } > iwram AT > rom
  __data_lma = LOADADDR(.data);

  .bss (NOLOAD) : ALIGN(4) {
    __bss_start = .;
    *(.bss .bss.* .gnu.linkonce.b.*)
    *(COMMON)
    . = ALIGN(4);
    __bss_end = .;
  } > iwram

  /* EWRAM: code and data that the start code copies from ROM. */
  .ewram : ALIGN(4) {
    __ewram_start = .;
    *(.ewram .ewram.* .ewram_data .ewram_data.*)
    . = ALIGN(4);
    __ewram_end = .;
  } > ewram AT > rom
  __ewram_lma = LOADADDR(.ewram);

  .sbss (NOLOAD) : ALIGN(4) {
    __sbss_start = .;
    *(.sbss .sbss.*)
    . = ALIGN(4);
    __sbss_end = .;
  } > ewram

  /* The heap of malloc(): the rest of EWRAM. */
  __heap_start = ALIGN(__sbss_end, 8);
  __heap_end = ORIGIN(ewram) + LENGTH(ewram);
  __rom_end = LOADADDR(.ewram) + SIZEOF(.ewram);

  ASSERT(__bss_end + __stack_min <= __sp_usr,
         "IWRAM overflow: .iwram, .data and .bss leave too small a stack")

  .ARM.attributes 0 : { KEEP(*(.ARM.attributes)) }
  .comment 0 : { *(.comment) }
  .debug_info 0 : { *(.debug_info) }
  .debug_abbrev 0 : { *(.debug_abbrev) }
  .debug_line 0 : { *(.debug_line) }
  .debug_str 0 : { *(.debug_str) }
  .debug_ranges 0 : { *(.debug_ranges) }
  .debug_loclists 0 : { *(.debug_loclists) }
  .debug_rnglists 0 : { *(.debug_rnglists) }
  .debug_line_str 0 : { *(.debug_line_str) }
  .debug_aranges 0 : { *(.debug_aranges) }
  .debug_frame 0 : { *(.debug_frame) }
  .debug_str_offsets 0 : { *(.debug_str_offsets) }
  .debug_addr 0 : { *(.debug_addr) }
  /DISCARD/ : { *(.note.GNU-stack) *(.gnu_debuglink) }
}
