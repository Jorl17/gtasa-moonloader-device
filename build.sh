#!/bin/sh
# Builds AppRecipes.MoonLoaderDevice.asi and its test. The 32-bit clang of llvm-mingw must be in PATH.
set -e
cd "$(dirname "$0")"
i686-w64-mingw32-clang -O2 -Wall -Wextra -Werror -shared -static -s -o AppRecipes.MoonLoaderDevice.asi moonloader_device.c
i686-w64-mingw32-clang -O1 -Wall -Wextra -static -Wl,--image-base=0x20000000,--no-dynamicbase -o test_moonloader_device.exe test_moonloader_device.c
