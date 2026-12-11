#!/bin/sh
# Build pico-quake2 for pico_shared HW_CONFIG 15 (the Olimex RP2040-PICO-PC with a Pimoroni
# Pico Plus 2), linked to run from the pico-bootLoader's app partition instead of
# from the start of flash.
#
# Differences from ./olimexpicopc-build.sh, which does the actual build:
#   * -DBUILD_FOR_BOOTLOADER=ON, which moves FLASH to ORIGIN 0x10080000 (see
#     cmake/BootPartition.cmake for the map) and defines BUILD_FOR_BOOTLOADER=1
#     for the C code.
#   * a separate build directory, so the two variants never share a CMake cache.
#
# pico-bootLoader does not offer pico-quake2 on this board yet. To install a build
# by hand, copy the UF2 to /emu/15/ on the bootloader's SD card; the game data stays
# in /roms/quake2. Quitting the game, or any reset, returns to the boot menu.
#
# BUILD=<dir> overrides the build directory.
# Artifact: build_bl_olimexpicopc/src/pico/quake2.uf2
set -e
cd "$(dirname "$0")"
BUILD=${BUILD:-build_bl_olimexpicopc}
export BUILD
exec ./olimexpicopc-build.sh -DBUILD_FOR_BOOTLOADER=ON "$@"
