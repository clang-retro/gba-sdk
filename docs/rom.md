# Making a ROM

The link gives an ELF file. `gbafix.py` makes the ROM from it:

```sh
python3 gbafix.py game.elf -o game.gba -t "MY GAME" -c ABCE -m 01 -r 1
```

| Option | Header field |
| --- | --- |
| `-t TITLE` | Title, up to 12 characters (upper case). |
| `-c CODE` | Game code, 4 characters. The default is `CLRE`. |
| `-m MAKER` | Maker code, 2 characters. The default is `00`. |
| `-r N` | Software version, 0 to 255. |
| `--logo FILE` | Copy the logo from FILE (see below). |
| `--pad` | Fill the ROM with `0xFF` to a power of two (for flash carts that need it). |

The tool always sets the fixed value `0x96` and the header checksum.
Give a ROM image instead of an ELF file to change its header in place.

## The Nintendo logo

The cartridge header must hold a copy of the Nintendo logo bitmap (156
bytes at offset 4). The BIOS of a real GBA compares it and does not
start a cartridge without it. The SDK does not have the logo, and the
repository must never have it.

Give `--logo` with one of these files:

- a file of the 156 logo bytes, or
- a GBA ROM that you own: the tool copies bytes 4 to 0x9F from it.

Without `--logo`, the logo area stays zero. mGBA with its replacement
BIOS, and the other emulators that skip the BIOS, run the ROM.

## Save types

Emulators and flash carts find the save type from an ID text in the
ROM. Put `SAVE_TYPE_SRAM;` at file scope in one source file to get
32 KiB of battery-backed SRAM (`gba/save.h`).
