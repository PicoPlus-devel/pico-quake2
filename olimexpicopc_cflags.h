#ifndef Q2_OLIMEXPICOPC_CFLAGS_H
#define Q2_OLIMEXPICOPC_CFLAGS_H 1
//
// Board configuration for pico-quake2 on pico_shared HW_CONFIG 15: the Olimex
// RP2040-PICO-PC, a carrier for a Pico-shaped module with HSTX video on its HDMI
// socket, a USB-A host port on the module's native USB, an SD card on SPI0, one
// NES/SNES controller port on the UEXT connector and a PWM audio jack.
//
// Force-included into every translation unit (see CMakeLists.txt). Pin values mirror
// pico_shared BoardConfigs.cmake HW_CONFIG 15 and pico-duke3D's olimexpicopc_cflags.h.
//
// Quake II needs 16 MB of flash and 8 MB of PSRAM, which a stock Pico 2 does not have,
// so the module must be a Pimoroni Pico Plus 2 (or another module with both). The build
// uses PICO_BOARD=pico2, as for HW_CONFIG 2 (adafruitdvisd_cflags.h); that header
// declares 4 MB of flash, which the build overrides (cmake/BootPartition.cmake) and
// q2_flash.c checks against the chip. PSRAM_CS_PIN is GPIO 8, as in pico_shared; the
// Pico Plus 2 has its PSRAM on GPIO 47, where q2_psram.c finds it when GPIO 8 has none.
//
// Differences from the Fruit Jam that the code branches on:
//
//   NO_USE_UART          GPIO 0/1, the pico2 UART pins, are the board's PS/2 port, so
//                        there is no console (-DQ2_NO_STDIO_UART=ON in the build
//                        scripts); the startup messages show on the screen only.
//   Q2_AUDIO_I2S_DRIVER  none: there is no I2S DAC. The audio jack is RC-filtered PWM
//                        (PWM_AUDIO_PIN_L/R, pico_shared's pwm_audio), which q2_audio.c
//                        feeds with the HDMI samples, and alone in DVI mode.
//   GPIOHSTXD1/D2        swapped compared with the Fruit Jam.
//   NES_PIN_*            one port with its own CLK and LAT, no second port.
//   WII_PIN_* -1         no Wii port.
//   no HAS_USBPIO        the USB host is the RP2350's own controller, wired to the
//                        board's USB-A socket, as pico_shared builds this config. At
//                        384 MHz its 48 MHz is divided from PLL_SYS, and clk_hstx runs
//                        from PLL_USB (q2_boot.c).
//

#define HW_CONFIG 15		// also selects nespad.cpp's PIO program (separate CLK/LAT)
#define Q2_BOARD_NAME "Olimex RP2040-PICO-PC + Pico Plus 2"

// --- Console: none -----------------------------------------------------------
// GPIO 0/1 are the PS/2 port, and the native USB port is the USB host. NO_USE_UART
// also keeps the hard-fault report off uart0, which is never out of reset (q2_boot.c).
#define NO_USE_UART 1

// --- HSTX / HDMI video lanes (read by pico_hdmi/video_output.c) -------------
// Inverted (D- = D+ - 1), like the Fruit Jam, but with D1 and D2 swapped: D1 on 19,
// D2 on 17.
#define GPIOHSTXCK 13
#define GPIOHSTXD0 15
#define GPIOHSTXD1 19
#define GPIOHSTXD2 17
#define GPIOHSTXINVERTED 1
#define USE_HSTX 1

// --- Audio: HDMI and the PWM jack, no I2S DAC ---------------------------------
// The I2S pins are unused (-1, as in BoardConfigs.cmake), and so is the codec.
#define Q2_AUDIO_I2S_DRIVER PICO_AUDIO_I2S_DRIVER_NONE
#define PICO_AUDIO_I2S_DATA_PIN -1
#define PICO_AUDIO_I2S_CLOCK_PIN_BASE -1
#define PICO_AUDIO_I2S_CLOCK_PINS_SWAPPED 0
#define PICO_AUDIO_I2S_PIO 1
#define PICO_AUDIO_I2S_RESET_PIN -1
#define PICO_AUDIO_I2S_INTERRUPT_PIN -1
#define PICO_AUDIO_I2S_INTERRUPT_IS_BUTTON 0
#define I2S_AUDIO_RING_SIZE 4096   // unused without I2S; keeps q2_audio.c's arithmetic
// PWM audio jack: RC-filtered PWM, left on GPIO 28, right on GPIO 27. GPIO 23 high
// takes the module's SMPS out of its power-save mode, which adds audible hiss to the
// PWM output. As BoardConfigs.cmake HW_CONFIG 15 and pico-duke3D.
#define PWM_AUDIO_PIN_L 28
#define PWM_AUDIO_PIN_R 27
#define PWM_AUDIO_SMPS_PIN 23

// --- No Wii port ---------------------------------------------------------------
// tlv320dac3100.c is still compiled and uses WIIPAD_I2C as an i2c_inst_t *, so it must
// name a valid instance.
#define WIIPAD_I2C i2c1
#define WII_PIN_SDA -1
#define WII_PIN_SCL -1

// --- SD card (hardware SPI0; PIO-SPI fallback available) --------------------
#define SD_TX 7    // MOSI
#define SD_RX 4    // MISO
#define SD_SCK 6
#define SD_CS 22
#define USE_SD 1
#define SDCARD_SPI spi0
#define SDCARD_PIO pio1

// --- PSRAM (QMI CS1 = GPIO 8, or GPIO 47 on a Pico Plus 2) -------------------
#define PSRAM_CS_PIN 8

// --- LED: blinks while a level's assets are copied into flash (q2_flash.c) ---
#define Q2_LED_PIN 25

// --- NES/SNES controller port (pico_shared nespad, PIO) ----------------------
// One port on the UEXT connector, with its own CLK and LAT. No second port.
#define NES_PIN_CLK 5
#define NES_PIN_DATA 20
#define NES_PIN_LAT 9
#define NES_PIO pio1
#define NES_PIN_CLK_1 -1
#define NES_PIN_DATA_1 -1
#define NES_PIN_LAT_1 -1
#define NES_PIO_1 pio1

// --- USB host: the native controller (no HAS_USBPIO, see above) ---------------

#endif // Q2_OLIMEXPICOPC_CFLAGS_H
