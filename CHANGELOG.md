# Changelog

pico-quake2 is a port of id Software's Quake II to boards built around the Raspberry Pi
RP2350 microcontroller. The picture goes out over HDMI, the game data is read from an SD
card, and the game is played with a USB gamepad or a USB keyboard and mouse.
Besides HDMI, LCD screens are supported, starting with the Fruit Jam Touch Deck.

[The files of this release are listed at the end of these notes](#downloads___).

## v0.6-alpha

### Added

- **Adafruit Fruit Jam with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562)**
  is now supported (`pico-quake2_fruitjamtd.uf2`). The game is shown on the display of
  the Touch Deck instead of over HDMI, and sound plays on the Fruit Jam's speaker or
  headphones. The game starts in full screen there. See
  [Fruit Jam Touch Deck](https://github.com/PicoPlus-devel/pico-quake2#fruit-jam-touch-deck).
- **Wii Classic controllers**, and NES and SNES Classic Mini controllers, on the Fruit
  Jam, the Touch Deck and the Pico Computer 3. They work like a USB gamepad. See
  [Wii controllers](https://github.com/PicoPlus-devel/pico-quake2#wii-controllers).
- **Murmulator M2** (`pico-quake2_murmulatorm2.uf2`) and **Olimex RP2040-PICO-PC**
  (`pico-quake2_olimexpicopc.uf2`), both with a Pimoroni Pico Plus 2 in place of the Pico
  2, are now supported. The Olimex has been tested, except a NES or SNES controller on its
  UEXT connector; the Murmulator M2 has not been tested yet. See
  [Boards](https://github.com/PicoPlus-devel/pico-quake2#boards).

### Changed

- Includes the changes of v0.5-alpha_bl (see
  [HISTORY.md](https://github.com/PicoPlus-devel/pico-quake2/blob/main/HISTORY.md)),
  which so far were only in pico-bootLoader's SD-card archive.

## v0.5-alpha

### Added

- **[Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3)** is now supported
  (`pico-quake2_picocomputer3.uf2`). Picture over HDMI, sound over HDMI and the audio
  jack at the same time, up to three USB devices (gamepad, keyboard, mouse) on the USB-A
  ports, and two NES/SNES controllers on the I/O header. Not yet tested on this board,
  and the pin assignment may still change. Thanks to javavi, who added the board to
  pico_shared.

## previous changes

See [HISTORY.md](https://github.com/PicoPlus-devel/pico-quake2/blob/main/HISTORY.md)

<a name="downloads___"></a>

## Downloads

| Board | Firmware |
|:--|:--|
| Adafruit Fruit Jam | [pico-quake2_fruitjam.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_fruitjam.uf2) |
| Pimoroni Pico Plus 2 with the Adafruit DVI and microSD breakouts (HW_CONFIG 2) | [pico-quake2_adafruitdvisd.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_adafruitdvisd.uf2) |
| Waveshare RP2350-PiZero on the PCB by Liu Szuping (HW_CONFIG 18) | [pico-quake2_pizeroliupcb.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_pizeroliupcb.uf2) |
| Pico Computer 3 (HW_CONFIG 17), not yet tested | [pico-quake2_picocomputer3.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_picocomputer3.uf2) |
| Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" (HW_CONFIG 19) | [pico-quake2_fruitjamtd.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_fruitjamtd.uf2) |
| Murmulator M2 with a Pimoroni Pico Plus 2 (HW_CONFIG 13), not yet tested | [pico-quake2_murmulatorm2.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_murmulatorm2.uf2) |
| Olimex RP2040-PICO-PC with a Pimoroni Pico Plus 2 (HW_CONFIG 15) | [pico-quake2_olimexpicopc.uf2](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_olimexpicopc.uf2) |

The game data for the SD card is in
[pico-quake2_demo_sdcard.zip](https://github.com/PicoPlus-devel/pico-quake2/releases/latest/download/pico-quake2_demo_sdcard.zip):
the Quake II demo (three levels). Unpack it to the root of the
card. It includes id Software's licence agreement for the demo, which must stay with the
data.

Installation is described in the
[README](https://github.com/PicoPlus-devel/pico-quake2#installing).
