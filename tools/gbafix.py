#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
"""Make a Game Boy Advance ROM (.gba) from a linked program.

    gbafix.py PROGRAM.elf -o GAME.gba [-t TITLE] [-c CODE] [-m MAKER]
              [-r VERSION] [--logo FILE] [--pad]

The input is the ELF file from the link (or a raw ROM image). The tool
writes the ROM image, sets the title, game code, maker code and version
in the cartridge header, and calculates the header checksum.

The header must hold the Nintendo logo, or a real GBA does not start the
program. The SDK does not have the logo. Give --logo with a file of the
156 logo bytes, or with a GBA ROM that you own: the tool copies the
bytes at offset 4 to 0x9F. Without --logo the logo area stays zero.
Emulators (mGBA with its replacement BIOS, for example) do not check it.
"""
import argparse
import struct
import sys

ROM_BASE = 0x08000000
ROM_MAX = 32 << 20
LOGO_OFF, LOGO_LEN = 0x04, 156
TITLE_OFF, CODE_OFF, MAKER_OFF = 0xA0, 0xAC, 0xB0
FIXED_OFF, VERSION_OFF, CHECK_OFF = 0xB2, 0xBC, 0xBD
HEADER_LEN = 0xC0


def elf_rom_image(data):
    """Give the ROM image of an ELF file: the bytes of each loadable
    segment, at its load address minus ROM_BASE."""
    if data[4] != 1 or data[5] != 1:
        sys.exit("gbafix: the ELF file is not 32-bit little endian")
    phoff, = struct.unpack_from("<I", data, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", data, 0x2A)
    image = bytearray()
    for i in range(phnum):
        p_type, p_offset, _, p_paddr, p_filesz = struct.unpack_from(
            "<IIIII", data, phoff + i * phentsize)
        if p_type != 1 or p_filesz == 0:
            continue
        if not ROM_BASE <= p_paddr < ROM_BASE + ROM_MAX:
            sys.exit("gbafix: segment at 0x%08X is not in ROM" % p_paddr)
        start = p_paddr - ROM_BASE
        end = start + p_filesz
        if end > ROM_MAX:
            sys.exit("gbafix: the program is larger than 32 MiB")
        if len(image) < end:
            image.extend(b"\0" * (end - len(image)))
        image[start:end] = data[p_offset:p_offset + p_filesz]
    return image


def read_logo(path):
    """Give the 156 logo bytes from a logo file or from a GBA ROM."""
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == LOGO_LEN:
        return data
    if len(data) >= HEADER_LEN:
        return data[LOGO_OFF:LOGO_OFF + LOGO_LEN]
    sys.exit("gbafix: %s is not a logo file (156 bytes) or a GBA ROM" % path)


def header_checksum(rom):
    """Give the complement check of header bytes 0xA0 to 0xBC."""
    chk = 0
    for b in rom[TITLE_OFF:CHECK_OFF]:
        chk -= b
    return (chk - 0x19) & 0xFF


def put_text(rom, off, length, text, what):
    """Write @p text, padded with zeros, in a header field."""
    raw = text.encode("ascii")
    if len(raw) > length:
        sys.exit("gbafix: the %s has more than %d characters" % (what, length))
    rom[off:off + length] = raw.ljust(length, b"\0")


def main():
    """Parse the arguments and write the ROM."""
    ap = argparse.ArgumentParser(description="Make a GBA ROM from a program.")
    ap.add_argument("input", help="ELF file from the link, or a ROM image")
    ap.add_argument("-o", "--output", help="the ROM (default: in place for a ROM image)")
    ap.add_argument("-t", "--title", help="title, up to 12 characters")
    ap.add_argument("-c", "--code", help="game code, 4 characters")
    ap.add_argument("-m", "--maker", help="maker code, 2 characters")
    ap.add_argument("-r", "--version", type=int, help="software version, 0 to 255")
    ap.add_argument("--logo", help="file with the logo bytes, or a GBA ROM to copy them from")
    ap.add_argument("--pad", action="store_true",
                    help="pad the ROM with 0xFF to a power of two")
    args = ap.parse_args()

    with open(args.input, "rb") as f:
        data = f.read()
    is_elf = data[:4] == b"\x7fELF"
    rom = elf_rom_image(data) if is_elf else bytearray(data)
    if len(rom) < HEADER_LEN:
        sys.exit("gbafix: the image is smaller than the cartridge header")
    output = args.output or (None if is_elf else args.input)
    if not output:
        sys.exit("gbafix: give -o for an ELF input")

    if args.logo:
        rom[LOGO_OFF:LOGO_OFF + LOGO_LEN] = read_logo(args.logo)
    if args.title is not None:
        put_text(rom, TITLE_OFF, 12, args.title.upper(), "title")
    if args.code is not None:
        put_text(rom, CODE_OFF, 4, args.code.upper(), "game code")
    if args.maker is not None:
        put_text(rom, MAKER_OFF, 2, args.maker.upper(), "maker code")
    if args.version is not None:
        rom[VERSION_OFF] = args.version & 0xFF
    rom[FIXED_OFF] = 0x96
    rom[CHECK_OFF] = header_checksum(rom)

    if args.pad:
        size = 1
        while size < len(rom):
            size <<= 1
        rom.extend(b"\xff" * (size - len(rom)))
    elif len(rom) & 3:
        rom.extend(b"\0" * (4 - (len(rom) & 3)))

    with open(output, "wb") as f:
        f.write(rom)


if __name__ == "__main__":
    main()
