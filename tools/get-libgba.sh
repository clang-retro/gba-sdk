#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Get the tested version of devkitPro libgba for build-libgba.sh. libgba
# is open source (LGPL with a static-link exception), not a Nintendo
# file.
#
#   tools/get-libgba.sh DIR
#
# DIR gets the libgba sources. Set LIBGBA_SRC=DIR for build-libgba.sh.
set -e
dir=${1:?usage: get-libgba.sh DIR}
LIBGBA_COMMIT=f0e44ce9ed57e1d21f148443223408fddeacfb9d

rm -rf "$dir"
git init -q "$dir"
git -C "$dir" fetch -q --depth 1 https://github.com/devkitPro/libgba "$LIBGBA_COMMIT"
git -C "$dir" -c advice.detachedHead=false checkout -q FETCH_HEAD
