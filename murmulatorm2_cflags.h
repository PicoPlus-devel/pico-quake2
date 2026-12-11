#ifndef Q2_MURMULATORM2_CFLAGS_H
#define Q2_MURMULATORM2_CFLAGS_H 1
//
// Board configuration for pico-quake2 on pico_shared HW_CONFIG 13: the Murmulator M2,
// a carrier for a Pico-shaped RP2350 module with HSTX video on its HDMI connector, a
// PCM5100A I2S DAC on the audio jack, an SD card on SPI0, two NES/SNES controller ports
// (shared CLK/LAT) and a Wii extension port on GPIO 0/1.
//
// Force-included into every translation unit (see CMakeLists.txt). Pin values mirror
// pico_shared BoardConfigs.cmake HW_CONFIG 13 and pico-duke3D's murmulatorm2_cflags.h.
//
// Quake II needs 16 MB of flash and 8 MB of PSRAM, which a stock Pico 2 does not have,
// so the module must be a Pimoroni Pico Plus 2 (or another module with both). The build
// uses PICO_BOARD=pico2, as for HW_CONFIG 2 (adafruitdvisd_cflags.h); that header
// declares 4 MB of flash, which the build overrides (cmake/BootPartition.cmake) and
// q2_flash.c checks against the chip. PSRAM_CS_PIN is the board's GPIO 8; the Pico
// Plus 2 has its PSRAM on GPIO 47, where q2_psram.c finds it when GPIO 8 has none.
//
// Differences from the Fruit Jam that the code branches on:
//
//   NO_USE_UART          GPIO 0/1, the pico2 UART pins, are the Wii port, so there is
//                        no console (-DQ2_NO_STDIO_UART=ON in the build scripts); the
//                        startup messages show on the screen only.
//   Q2_AUDIO_I2S_DRIVER  PCM5100A: no codec and no headphone detect, so q2_audio.c
//                        plays to HDMI and I2S at the same time.
//   NES_PIN_*            the two controller ports, polled by q2_nespad.cpp. Both share
//                        CLK and LAT, which HW_CONFIG 13 selects in nespad.cpp.
//   WII_PIN_*            the Wii port on i2c0, with the bus to itself (no codec).
//   no HAS_USBPIO        the USB host is the RP2350's own controller, on the module's
//                        USB port (through an OTG adapter), as pico_shared builds this
//                        config. At 384 MHz its 48 MHz is divided from PLL_SYS, and
//                        clk_hstx runs from PLL_USB (q2_boot.c).
//   PICO_BOARD_DEFAULT_DVI  HW_CONFIG 13 starts in DVI mode until another mode is
//                        chosen (pico_bootcfg.h), as the emulators do on the M2.
//

#define HW_CONFIG 13		// also selects nespad.cpp's PIO program (shared CLK/LAT)
#define Q2_BOARD_NAME "Murmulator M2 + Pico Plus 2"

// --- Console: none -----------------------------------------------------------
// GPIO 0/1 are the Wii port, and the native USB port is the USB host. NO_USE_UART
// also keeps the hard-fault report off uart0, which is never out of reset (q2_boot.c).
#define NO_USE_UART 1

// --- HSTX / HDMI video lanes (read by pico_hdmi/video_output.c) -------------
// Same lanes as the Fruit Jam, also inverted (D- = D+ - 1).
#define HSTX_CKP 13
#define HSTX_D0P 15
#define HSTX_D1P 17
#define HSTX_D2P 19
#define GPIOHSTXCK HSTX_CKP
#define GPIOHSTXD0 HSTX_D0P
#define GPIOHSTXD1 HSTX_D1P
#define GPIOHSTXD2 HSTX_D2P
#define GPIOHSTXINVERTED 1
#define USE_HSTX 1

// --- I2S audio: PCM5100A DAC (the audio jack) ---------------------------------
#define Q2_AUDIO_I2S_DRIVER PICO_AUDIO_I2S_DRIVER_PCM5000A
#define PICO_AUDIO_I2S_DATA_PIN 9
#define PICO_AUDIO_I2S_CLOCK_PIN_BASE 10
#define PICO_AUDIO_I2S_CLOCK_PINS_SWAPPED 0
#define PICO_AUDIO_I2S_PIO 1
#define PICO_AUDIO_I2S_RESET_PIN -1
#define PICO_AUDIO_I2S_INTERRUPT_PIN -1
#define PICO_AUDIO_I2S_INTERRUPT_IS_BUTTON 0
#define I2S_AUDIO_COMPENSATE_DC_OFFSET 1	// PCM510x: DC blocker in audio_i2s.c
#define I2S_AUDIO_RING_SIZE 4096   // samples (16 KB); q2_audio.c keeps half of it queued

// --- Wii extension port (q2_wiipad.cpp) -------------------------------------
// i2c0 on GPIO 0/1, the pins the UART would want (see NO_USE_UART). No TLV320 here, so
// the pad has the bus to itself; tlv320dac3100.c is still compiled and uses WIIPAD_I2C
// as an i2c_inst_t *, which i2c0 is.
#define WIIPAD_I2C i2c0
#define WII_PIN_SDA 0
#define WII_PIN_SCL 1

// --- SD card (hardware SPI0; PIO-SPI fallback available) --------------------
#define SD_TX 7    // MOSI
#define SD_RX 4    // MISO
#define SD_SCK 6
#define SD_CS 5
#define USE_SD 1
#define SDCARD_SPI spi0
#define SDCARD_PIO pio1

// --- PSRAM (QMI CS1 = GPIO 8, or GPIO 47 on a Pico Plus 2) -------------------
#define PSRAM_CS_PIN 8

// --- LED: blinks while a level's assets are copied into flash (q2_flash.c) ---
#define Q2_LED_PIN 25

// --- NES/SNES controller ports (pico_shared nespad, PIO) ---------------------
// Both ports share CLK (GPIO 20) and LAT (GPIO 21); only DATA differs, so nespad.cpp
// runs two lockstep state machines released by the same PIO IRQ (the HW_CONFIG
// 12/13/17 program). No SNES Mouse: that program does not have the timing it needs.
#define NES_PIN_CLK 20
#define NES_PIN_DATA 26
#define NES_PIN_LAT 21
#define NES_PIO pio1
#define NES_PIN_CLK_1 20
#define NES_PIN_DATA_1 27
#define NES_PIN_LAT_1 21
#define NES_PIO_1 pio1

// --- USB host: the native controller (no HAS_USBPIO, see above) ---------------

#endif // Q2_MURMULATORM2_CFLAGS_H
