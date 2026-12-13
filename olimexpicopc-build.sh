#!/bin/sh
# Build pico-quake2 for pico_shared HW_CONFIG 15: the Olimex RP2040-PICO-PC with a Pimoroni
# Pico Plus 2 in place of the Pico 2 (see olimexpicopc_cflags.h for the wiring).
#
# PICO_BOARD=pico2, as for HW_CONFIG 2. The module must still have 16 MB of flash
# and 8 MB of PSRAM, such as the Pico Plus 2. GPIO 0/1 are taken on this board,
# so -DQ2_NO_STDIO_UART=ON: no console, the startup messages show on the screen.
#
# Uses PICO_SDK_PATH from the environment. BUILD=<dir> overrides the build
# directory (buildAll.sh builds releases in a fresh one).
# Artifact: build_olimexpicopc/src/pico/quake2.uf2
set -e
TAG=olimexpicopc
BUILD=${BUILD:-build_${TAG}}

if [ -z "${PICO_SDK_PATH}" ]; then
    echo "PICO_SDK_PATH is not set" >&2
    exit 1
fi

cmake -S . -B "$BUILD" \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DPICO_SDK_PATH="${PICO_SDK_PATH}" \
    -DPICO_PLATFORM=rp2350-arm-s \
    -DPICO_BOARD=pico2 \
    -DQ2_BOARD=${TAG} \
    -DQ2_NO_STDIO_UART=ON \
    ${CMAKE_ARGS} "$@"

cmake --build "$BUILD" -j"$(nproc)"

echo
echo "Artifact: $BUILD/src/pico/quake2.uf2"
