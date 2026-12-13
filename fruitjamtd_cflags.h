#ifndef Q2_FRUITJAMTD_CFLAGS_H
#define Q2_FRUITJAMTD_CFLAGS_H 1
//
// Board configuration for pico-quake2 on the Adafruit Fruit Jam with the Fruit Jam
// Touch Deck 2.8" (Rev B) (HW_CONFIG 19): the Fruit Jam (fruitjam_cflags.h) with
// the picture on the Deck's ILI9341 320x240 SPI LCD instead of HDMI (src/pico/q2_lcd.c),
// the sound on the Fruit Jam's own audio output, and the console over USB CDC on the
// USB-C port: the Deck wires a button to GPIO 44, the Fruit Jam's UART TX. The two
// USB-A ports stay USB hosts on PIO USB. Touch and the Deck buttons are not used.
//
// Force-included into every translation unit (see CMakeLists.txt). The vendored
// pico_shared drivers read these macros at compile time. The pico-sdk board header
// (adafruit_fruit_jam.h) guards its defaults with #ifndef, so these win.
// Pin values mirror pico-duke3D's fruitjam_cflags.h and pico_shared BoardConfigs.cmake.
//

#define HW_CONFIG 19
#define Q2_BOARD_NAME "Adafruit Fruit Jam Touch Deck"

// --- Console: USB CDC, no UART ---------------------------------------------
// GPIO 44, the Fruit Jam's UART TX, is a Deck button, so stdio runs over USB CDC
// (-DQ2_USB_CDC_STDIO=ON in the build scripts, which this repeats for the C code);
// NO_USE_UART keeps the hard-fault report off the UART (q2_boot.c).
#define Q2_USB_CDC_STDIO 1
#define NO_USE_UART 1

// --- LCD (3rdparty/pico_shared_drivers/drivers/ili9341) ----------------------
// In place of HDMI (-DQ2_LCD=ON in the build scripts, which this repeats for the C
// code). Pins as pico_shared BoardConfigs.cmake HW_CONFIG 19.
#define Q2_LCD 1
#define LCD_SPI spi1
#define LCD_PIN_SCK 30
#define LCD_PIN_MOSI 31
#define LCD_PIN_MISO 28          // scan line read-back
#define LCD_PIN_CS 6
#define LCD_PIN_DC 7
#define LCD_PIN_RST 41
#define LCD_PIN_BL 10
#define LCD_PIN_HOLD_HIGH 46     // the ESP32-C6's chip select on the same bus
// clk_peri is 384 MHz (q2_boot.c), so 64 MHz is the divisor 6.
#define LCD_SPI_MAX_HZ 64000000

// --- I2S audio + TLV320DAC3100 codec (headphone jack) -----------------------
#define Q2_AUDIO_I2S_DRIVER PICO_AUDIO_I2S_DRIVER_TLV320
#define PICO_AUDIO_I2S_DATA_PIN 24
#define PICO_AUDIO_I2S_CLOCK_PIN_BASE 26
#define PICO_AUDIO_I2S_CLOCK_PINS_SWAPPED 0
#define PICO_AUDIO_I2S_PIO 1
#define PICO_AUDIO_I2S_RESET_PIN 22
// PERIPH_RESET (active low): resets the DAC and other on-board peripherals.
// q2_boot.c holds it high (released), as pico-duke3D does.
#define Q2_PERIPH_RESET_PIN 22
#define PICO_AUDIO_I2S_INTERRUPT_PIN 23
#define PICO_AUDIO_I2S_INTERRUPT_IS_BUTTON 0
#define I2S_AUDIO_RING_SIZE 4096   // samples (16 KB); q2_audio.c keeps half of it queued
#define WIIPAD_I2C i2c0
#define WII_PIN_SDA 20
#define WII_PIN_SCL 21

// --- SD card (hardware SPI0; PIO-SPI fallback available) --------------------
#define SD_TX 35   // MOSI
#define SD_RX 36   // MISO
#define SD_SCK 34
#define SD_CS 39
#define USE_SD 1
#define SDCARD_SPI spi0
#define SDCARD_PIO pio1

// --- PSRAM (8 MB APS6404 on QMI CS1 = GPIO 47) ------------------------------
#define PSRAM_CS_PIN 47

// --- LED: blinks while a level's assets are copied into flash (q2_flash.c) ---
// The red LED; the NeoPixels are not used.
#define Q2_LED_PIN 29

// --- USB host on Pico-PIO-USB -----------------------------------------------
#define HAS_USBPIO
#define PIN_USB_HOST_DP (1u)
#define PIN_USB_HOST_DM (2u)
#define PIN_USB_HOST_VBUS (11u)

#endif // Q2_FRUITJAMTD_CFLAGS_H
