#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build the examples and the tests, and run them in mGBA (tools/mgba-run)
# with its replacement BIOS. No Nintendo file is used.
#
#   CC=.../bin/clang CFG=.../bin/gba.cfg MGBA_RUN=.../mgba-run \
#     [CFG_LIBGBA=.../bin/gba-libgba.cfg] tests/run-tests.sh [OUT]
#
# With CFG_LIBGBA, the script also tests devkitPro libgba
# (build-libgba.sh).
# clang++ must be next to CC. OUT (default ./tests-out) gets the ROMs,
# their output and the screenshots.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
CC=${CC:-clang}
CFG=${CFG:-gba.cfg}
MGBA_RUN=${MGBA_RUN:-mgba-run}
out=${1:-$PWD/tests-out}
mkdir -p "$out"
gbafix="python3 $here/tools/gbafix.py"
fail=0

# The SDK headers of the source tree; empty for libgba programs.
inc="-I$here/include"

ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# build NAME SOURCE FLAGS...: compile and link SOURCE, then make NAME.gba.
build() {
  name=$1 src=$2
  shift 2
  case $src in *.cpp) cc="$CC++" ;; *) cc=$CC ;; esac
  if $cc --config="$CFG" -Wall -Werror $inc "$@" "$src" \
      -o "$out/$name.elf" >"$out/$name.build.log" 2>&1 &&
    $gbafix "$out/$name.elf" -o "$out/$name.gba" -t "$name" >>"$out/$name.build.log" 2>&1; then
    ok "build $name"
  else
    bad "build $name"
    cat "$out/$name.build.log"
  fi
}

# run NAME TEXT [mgba-run options]: run NAME.gba; it must exit with 0
# and print TEXT.
run() {
  name=$1 text=$2
  shift 2
  [ -f "$out/$name.gba" ] || { bad "run $name (no ROM)"; return; }
  if "$MGBA_RUN" "$@" "$out/$name.gba" >"$out/$name.log" 2>&1 &&
    grep -q "$text" "$out/$name.log"; then
    ok "run $name"
  else
    bad "run $name"
    tail -20 "$out/$name.log"
  fi
}

for opt in O0 O2 Os; do
  build "abitest-$opt" "$here/tests/abitest.c" "-$opt"
  run "abitest-$opt" '^PASS$'
done
build hello "$here/examples/hello.c" -O2
run hello "hello done" -s "$out/hello.png"
build mode3 "$here/examples/mode3.c" -O2
# Press A at frame 60: the program stops and the runner takes the picture.
run mode3 "A pressed" -k 60:1 -k 62:0 -s "$out/mode3.png"
if python3 "$here/tests/check-pixels.py" "$out/mode3.png" \
    30,30=ff0000 110,70=00ff00 190,110=0000ff 0,0=000063; then
  ok "mode3 pixels"
else
  bad "mode3 pixels"
fi
if python3 "$here/tests/check-pixels.py" "$out/hello.png" 239,159=000063; then
  ok "console pixels"
else
  bad "console pixels"
fi
for opt in O2 Os; do
  build "cxx26-$opt" "$here/examples/cxx26.cpp" "-$opt" -std=c++26
  run "cxx26-$opt" '^PASS$'
done
if [ -n "$CFG_LIBGBA" ]; then
  # libgba: build with gba-libgba.cfg. At frame 100 the text is on the
  # screen; A at frame 120 stops the program.
  CFG_SDK=$CFG CFG=$CFG_LIBGBA inc=
  build libgba-demo "$here/examples/libgba-demo.c" -O2
  CFG=$CFG_SDK inc="-I$here/include"
  run libgba-demo "A pressed" -k 120:1 -k 122:0 -S 100 -s "$out/libgba-demo.png"
  if python3 "$here/tests/check-pixels.py" "$out/libgba-demo.png" \
      12,16=ffffff 239,159=396ba5; then
    ok "libgba console pixels"
  else
    bad "libgba console pixels"
  fi
fi
build bench "$here/tests/bench.c" -O2
run bench "bench done"
[ -f "$out/bench.log" ] && cat "$out/bench.log"

# gbafix: the logo comes from a file, and the header checksum is right.
head -c 156 /dev/urandom >"$out/logo.bin"
if $gbafix "$out/hello.elf" -o "$out/hello-logo.gba" -t LOGOTEST -c ABCD \
    -m 01 -r 3 --logo "$out/logo.bin" --pad &&
  python3 - "$out/hello-logo.gba" "$out/logo.bin" <<'PY'
import sys
rom = open(sys.argv[1], "rb").read()
logo = open(sys.argv[2], "rb").read()
assert rom[4:160] == logo, "logo"
assert rom[0xA0:0xB2] == b"LOGOTEST\0\0\0\0ABCD01", rom[0xA0:0xB2]
assert rom[0xB2] == 0x96 and rom[0xBC] == 3
assert (-sum(rom[0xA0:0xBD]) - 0x19) & 0xFF == rom[0xBD], "checksum"
assert len(rom) & (len(rom) - 1) == 0, "padding"
PY
then
  ok "gbafix header"
else
  bad "gbafix header"
fi
exit $fail
