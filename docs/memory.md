# Memory and sections

## The memory of the GBA

| Area | Address | Size | Bus | Use in the SDK |
| --- | --- | --- | --- | --- |
| BIOS | `0x00000000` | 16 KiB | 32 bits | The BIOS functions (`gba/bios.h`). |
| EWRAM | `0x02000000` | 256 KiB | 16 bits, 2 wait states | `.ewram`, `.sbss`, the heap. |
| IWRAM | `0x03000000` | 32 KiB | 32 bits, no wait states | `.iwram`, `.data`, `.bss`, the stacks. |
| I/O | `0x04000000` | 1 KiB | 32 bits | The registers. |
| Palette | `0x05000000` | 1 KiB | 16 bits | `pal_bg_mem`, `pal_obj_mem`. |
| VRAM | `0x06000000` | 96 KiB | 16 bits | `vid_mem`, `tile_mem()`, `se_mem()`. |
| OAM | `0x07000000` | 1 KiB | 32 bits | `oam_mem`. |
| ROM | `0x08000000` | up to 32 MiB | 16 bits | Code, read-only data. |
| SRAM | `0x0E000000` | 32 KiB | 8 bits | Saved data (`gba/save.h`). |

Do not write bytes to VRAM, the palette or OAM: an 8-bit write there
writes the byte to both halves of a 16-bit unit. The SDK `memcpy` and
`memset` use 16-bit and 32-bit writes when the addresses are even.

## Sections

| Macro | Section | Where it goes |
| --- | --- | --- |
| (none) | `.text`, `.rodata` | ROM |
| (none) | `.data`, `.bss` | IWRAM |
| `IWRAM_CODE` | `.iwram.text` | IWRAM, ARM code |
| `IWRAM_DATA` | `.iwram.data` | IWRAM |
| `EWRAM_CODE` | `.ewram.text` | EWRAM |
| `EWRAM_DATA` | `.ewram.data` | EWRAM |
| `EWRAM_BSS` | `.sbss` | EWRAM, set to zero |

The start code copies `.iwram`, `.data` and `.ewram` from ROM to RAM,
and sets `.bss` and `.sbss` to zero.

## Stacks

The BIOS uses the last 256 bytes of IWRAM (from `0x03007F00`). The
stacks go down from there:

| Stack | Top |
| --- | --- |
| IRQ mode | `0x03007FA0` |
| Supervisor mode (BIOS calls) | `0x03007FE0` |
| System mode (the program) | `0x03007F00` |

The program stack uses the IWRAM that `.iwram`, `.data` and `.bss` do
not use. The link fails if less than 4 KiB stays for it. To change the
limit, define `__stack_min` with the linker option
`-Wl,--defsym,__stack_min=0x2000`.

## The heap

`malloc()` uses the memory from the end of `.sbss` to the end of EWRAM.
