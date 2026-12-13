# pico-quake2 -- Quake II for RP2350 boards with HSTX video, PSRAM and an SD card.
#
# The engine (src/quake2, libq2.a) is built by cmake/q2_engine.cmake; the RP2350
# platform layer and the link step are in src/pico. See TECHNICAL.md.

cmake_minimum_required(VERSION 3.13)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# --- Board selection --------------------------------------------------------
# Q2_BOARD names the <tag>_cflags.h header that is force-included into every
# translation unit; everything board-specific comes from that header.
#
#   fruitjam      Adafruit Fruit Jam   (HW_CONFIG 8, PIO-USB, TLV320)
#   adafruitdvisd Pico Plus 2 + Adafruit DVI and SD breakouts
#                                      (HW_CONFIG 2, native USB, PCM5100A, NES/SNES ports)
#   pizeroliupcb  Waveshare RP2350-PiZero on Liu Szuping's PCB
#                                      (HW_CONFIG 18, PIO-USB, PCM5102, NES/SNES ports)
#   picocomputer3 Pico Computer 3      (HW_CONFIG 17, native USB, PCM5102, NES/SNES ports)
#   murmulatorm2  Murmulator M2 with a Pico Plus 2
#                                      (HW_CONFIG 13, native USB, PCM5100A, NES/SNES ports, Wii)
#   olimexpicopc  Olimex RP2040-PICO-PC with a Pico Plus 2
#                                      (HW_CONFIG 15, native USB, PWM jack, one NES/SNES port)
#
set(Q2_BOARD "fruitjam" CACHE STRING "Board tag: selects <tag>_cflags.h")
if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${Q2_BOARD}_cflags.h")
    message(FATAL_ERROR "Q2_BOARD=${Q2_BOARD} but ${Q2_BOARD}_cflags.h does not exist.")
endif()
message(STATUS "pico-quake2 board: ${Q2_BOARD}")

# Version stamp recorded in the UF2's binary info (the release build passes the tag).
set(Q2_RELEASE_VERSION "dev" CACHE STRING "Version stamp recorded in the UF2 binary info")

# --- Defaults, so a plain `cmake -S . -B build` works -------------------------
# These must precede pico_sdk_init.cmake, which selects the toolchain.
if (NOT PICO_BOARD)
    set(PICO_BOARD adafruit_fruit_jam CACHE STRING "Target board")
endif()
if (NOT PICO_PLATFORM)
    set(PICO_PLATFORM rp2350-arm-s CACHE STRING "RP2350 ARM secure")
endif()
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type")
endif()

if (NOT PICO_SDK_PATH)
    if (DEFINED ENV{PICO_SDK_PATH})
        set(PICO_SDK_PATH $ENV{PICO_SDK_PATH})
    else()
        message(FATAL_ERROR "Set PICO_SDK_PATH (env var or -DPICO_SDK_PATH=...)")
    endif()
endif()
# The SDK path may be a symlink; use one representation so reconfigures agree.
get_filename_component(PICO_SDK_PATH "${PICO_SDK_PATH}" REALPATH)
set(PICO_SDK_PATH "${PICO_SDK_PATH}" CACHE PATH "Path to the Raspberry Pi Pico SDK" FORCE)

# Pico-PIO-USB (USB host on GPIO 1/2 via PIO). The SDK's tinyusb reads this
# variable in check_and_add_pico_pio_usb_support().
if (NOT PICO_PIO_USB_PATH AND DEFINED ENV{PICO_PIO_USB_PATH})
    set(PICO_PIO_USB_PATH $ENV{PICO_PIO_USB_PATH})
endif()

# Board headers the pico-sdk does not ship (waveshare_rp2350_pizero for
# HW_CONFIG 18, copied verbatim from pico_shared/boards). The SDK's own headers
# are still found by name for every other board.
list(APPEND PICO_BOARD_HEADER_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/boards)

include(${PICO_SDK_PATH}/pico_sdk_init.cmake)

project(pico_quake2 C CXX ASM)

# Bootloader variant: link into the pico-bootLoader app partition (see
# cmake/BootPartition.cmake). Visible to C as BUILD_FOR_BOOTLOADER.
option(BUILD_FOR_BOOTLOADER "Link for the pico-bootLoader app partition" OFF)

# Fruit Jam Touch Deck (fruitjamtd): Q2_LCD puts the picture on the Deck's ILI9341
# SPI LCD (src/pico/q2_lcd.c and the ili9341 driver) instead of HDMI, and
# Q2_USB_CDC_STDIO the console on USB CDC on the native USB port, as the Deck has a
# button on the UART's TX pin. Both are set by fruitjamtd-build*.sh, and
# fruitjamtd_cflags.h repeats them for the C code; OFF leaves every other board
# unchanged.
option(Q2_LCD "ILI9341 SPI LCD instead of HDMI (Fruit Jam Touch Deck)" OFF)
option(Q2_USB_CDC_STDIO "stdio over USB CDC on the native USB port" OFF)
# Murmulator M2 and Olimex RP2040-PICO-PC: GPIO 0/1, the UART's pins, are the M2's Wii
# port and the Olimex's PS/2 port, and the native USB port is the USB host, so there is
# no console at all (as pico-duke3D's DUKE_NO_STDIO_UART). Set by their build scripts.
option(Q2_NO_STDIO_UART "no stdio at all: the UART pins are used for something else" OFF)
if (BUILD_FOR_BOOTLOADER)
    add_compile_definitions(BUILD_FOR_BOOTLOADER=1)
endif()
include(cmake/BootPartition.cmake)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Force-include the board header into every C/C++ translation unit (not ASM).
set(Q2_BOARD_CFLAGS "${CMAKE_CURRENT_SOURCE_DIR}/${Q2_BOARD}_cflags.h")
if (NOT CMAKE_C_FLAGS MATCHES "${Q2_BOARD}_cflags.h")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -include ${Q2_BOARD_CFLAGS} -g3 -ggdb")
endif()
if (NOT CMAKE_CXX_FLAGS MATCHES "${Q2_BOARD}_cflags.h")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -include ${Q2_BOARD_CFLAGS} -g3 -ggdb")
endif()

# gcc 14 turns some legacy C diagnostics into errors by default; the 1997 sources
# need them to stay warnings (as in pico-duke3D).
set(Q2_LEGACY_C_DIALECT
    -Wno-error=int-conversion
    -Wno-error=incompatible-pointer-types
    -Wno-error=implicit-function-declaration
    -Wno-error=implicit-int
)
if (CMAKE_C_COMPILER_ID STREQUAL "GNU" AND CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 14)
    list(APPEND Q2_LEGACY_C_DIALECT
        -Wno-error=return-mismatch
        -Wno-error=declaration-missing-parameter-type
    )
endif()
foreach(_flag IN LISTS Q2_LEGACY_C_DIALECT)
    add_compile_options("$<$<COMPILE_LANGUAGE:C>:${_flag}>")
endforeach()

pico_sdk_init()

# --- Vendored pico_shared drivers (3rdparty/pico_shared_drivers) -------------
# i2c_bus_recovery before tlv320dac3100, which links it
add_subdirectory(3rdparty/pico_shared_drivers/drivers/i2c_bus_recovery)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/tlv320dac3100)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/pico_audio_i2s)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/pico_hdmi)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/ili9341)   # Fruit Jam Touch Deck LCD (Q2_LCD)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/pico_fatfs)
add_subdirectory(3rdparty/pico_shared_drivers/drivers/pico_psram)

# USB host input (keyboard, mouse, gamepads incl. XInput) on Pico-PIO-USB. The call
# inside tinyusb's family.cmake ran before pico_sdk_init() and did nothing; this one
# creates tinyusb_pico_pio_usb.
check_and_add_pico_pio_usb_support()
if (NOT TARGET tinyusb_pico_pio_usb)
    message(FATAL_ERROR "tinyusb_pico_pio_usb is missing: set PICO_PIO_USB_PATH (now '${PICO_PIO_USB_PATH}')")
endif()
add_subdirectory(3rdparty/tusb_xinput)
add_subdirectory(3rdparty/pico_shared_drivers/usb_hid)
# NES/SNES controller ports. Linked on every board: q2_nespad.cpp only uses it when
# the board header defines NES_PIN_CLK, and the linker drops it otherwise.
add_subdirectory(3rdparty/pico_shared_drivers/nespad)
# Wii extension controllers over I2C. Linked on every board: wiipad.cpp and
# q2_wiipad.cpp compile away when the board header sets WII_PIN_SDA to -1.
add_subdirectory(3rdparty/pico_shared_drivers/wiipad)
# The PWM audio jack of the Olimex RP2040-PICO-PC. Linked on every board: pwm_audio.c
# compiles to nothing when the board header does not set PWM_AUDIO_PIN_L.
add_subdirectory(3rdparty/pico_shared_drivers/pwm_audio)

include(cmake/q2_engine.cmake)

add_subdirectory(src/pico)
