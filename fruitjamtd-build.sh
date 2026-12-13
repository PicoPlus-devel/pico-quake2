#!/bin/sh
# Build pico-quake2 for the Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8"
# (HW_CONFIG 19): the picture on the Deck's SPI LCD, the console over USB CDC.
#
# Uses PICO_SDK_PATH from the environment. BUILD=<dir> overrides the build
# directory (buildAll.sh builds releases in a fresh one).
# Artifact: build_fruitjamtd/src/pico/quake2.uf2
set -e
TAG=fruitjamtd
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
    -DPICO_BOARD=adafruit_fruit_jam \
    -DQ2_BOARD=${TAG} \
    -DQ2_LCD=ON \
    -DQ2_USB_CDC_STDIO=ON \
    ${CMAKE_ARGS} "$@"

cmake --build "$BUILD" -j"$(nproc)"

echo
echo "Artifact: $BUILD/src/pico/quake2.uf2"
