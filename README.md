# pico-quake2

A port of id Software's Quake II to boards built around the Raspberry Pi RP2350
microcontroller: the Adafruit Fruit Jam, a Pimoroni Pico Plus 2 with the Adafruit DVI
and microSD breakouts, a Waveshare RP2350-PiZero on the PCB by Liu Szuping, the Pico
Computer 3, the Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" display, and the
Murmulator M2 and the Olimex RP2040-PICO-PC with a Pimoroni Pico Plus 2 (see
[Boards](#boards)). The picture goes out over HDMI, or to an LCD screen, starting with the
display of the Touch Deck, sound over HDMI or a headphone output, and the game is played
with a USB gamepad or a USB keyboard and mouse. The game data is read from an SD card.

> [!WARNING]
> **This is an early pre-release, and a lot remains to be fixed.** The three levels of
> the Quake II demo load and can be played, and saving works. However, the frame rate
> is low, few boards and gamepads have been tested, and crashes and other errors are
> to be expected. Read [Status and limitations](#status-and-limitations) before
> installing.

## Screenshots

| | |
|---|---|
| ![The main menu, opened over the attract demo](docs/screenshots/main-menu.png) | ![A firefight in the warehouse of the first demo level](docs/screenshots/demo1-firefight.png) |
| Main menu | First demo level |
| ![An enemy between the crates of the first demo level](docs/screenshots/demo1-warehouse.png) | ![A corridor of the second demo level with a health pickup message](docs/screenshots/demo2-corridor.png) |
| First demo level | Second demo level |
| ![Gunfire crossing a room of the second demo level](docs/screenshots/demo2-firefight.png) | ![The help computer with the objectives of the third demo level](docs/screenshots/demo3-help-computer.png) |
| Second demo level | Help computer, third demo level |

The screenshots show the picture as the board produces it, with its default settings:
the game draws 320×240 pixels, which are doubled to 640×480 for HDMI, with the view at
70% of the screen and the brightness raised. They were rendered on a PC by the port's
test program, which runs the same game code and reproduces the board's colour depth.

## Status and limitations

### What works

- The three levels of the shareware demo, the attract demo and the menus
- Video over HDMI at 640×480, or on the 320×240 display of the Fruit Jam Touch Deck
- Sound effects over HDMI, the Fruit Jam's headphone jack, a PCM5100A DAC on the Pico
  Plus 2 board, or the audio jack of the RP2350-PiZero PCB, the Pico Computer 3, the
  Murmulator M2 or the Olimex RP2040-PICO-PC (see [Sound](#sound))
- USB gamepad, keyboard and mouse input, tested with a DualShock 4 and a USB keyboard and
  mouse (see [Controls](#controls))
- NES and SNES controllers in the controller ports of the Pico Plus 2 board, the
  RP2350-PiZero PCB and the Murmulator M2, on the I/O header of the Pico Computer 3, and
  on the UEXT connector of the Olimex RP2040-PICO-PC; an original SNES Mouse on the first
  two
- Wii Classic controllers on the Fruit Jam, the Fruit Jam Touch Deck, the Pico Computer 3
  and the Murmulator M2
- Savegames and settings on the SD card
- Errors are shown on the screen, so no serial cable or computer is needed to find out
  what went wrong

### Known limitations

- **Low frame rate.** The demo levels run at about 20 to 25 frames per second, and
  slower in busy scenes. To get there, the view fills only 70% of the screen by default.
  A larger view lowers the frame rate further.
- **Four boards.** Only the boards listed under [Boards](#boards) are supported. The port
  needs an RP2350 with 8 MB of PSRAM and 16 MB of flash memory; other boards with that
  much memory may follow. Boards with 8 MB of flash memory or less do not work: the
  textures, models and sounds of a level must all fit in the flash memory, and those of
  most levels do not (see [TECHNICAL.md](TECHNICAL.md#8-mb-flash-boards-investigated-not-supported)).
- **Overclocked.** The RP2350 runs at 384 MHz, more than twice its rated 150 MHz, with
  its core voltage at 1.35 V, just above the 1.30 V limit of the chip's regulator. Both
  are outside the chip's specification. This has been reliable on the test boards.
- **Slow first load of each level.** The first time a level is loaded, its textures,
  models and sounds are copied from the SD card into the board's flash memory. This
  takes a few minutes, considerably longer than later loads of the same level. A notice
  on the screen says so, and the board's LED blinks while the copy is in progress. The
  copy is kept when the board is switched off; if the board is reset during the copy,
  the next load continues from what was already copied. If other firmware overwrites
  that part of the flash, or the game data on the card changes, the copy is checked and
  refreshed automatically.
- **Only the demo has been tested.** The data files of the full game are read the same
  way, but none of its levels have been tried, and some may not fit in memory.
- **Untested input devices.** Of the USB gamepads, only a Sony DualShock 4 has been
  tested. Xbox-compatible (XInput) pads and other USB gamepads are supported by the code
  but have not been tested yet.
- **Not every action is on the gamepad.** Using an inventory item, such as Quad Damage
  or the rebreather, and selecting a weapon directly require a keyboard.
- **No music.** The original game played its music from the CD, which is not supported.
  The demo has no music.
- **Not supported:** multiplayer, mission packs and mods.

Problems can be reported on the
[issues page](https://github.com/PicoPlus-devel/pico-quake2/issues). Please include the
text shown on the screen, if any.

## Boards

| Board | Firmware file |
|---|---|
| [Adafruit Fruit Jam](https://www.adafruit.com/product/6200) | `pico-quake2_fruitjam.uf2` |
| Pimoroni Pico Plus 2 with the Adafruit DVI breakout and microSD breakout (pico_shared hardware configuration 2) | `pico-quake2_adafruitdvisd.uf2` |
| Waveshare RP2350-PiZero on the PCB by Liu Szuping (pico_shared hardware configuration 18) | `pico-quake2_pizeroliupcb.uf2` |
| [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3) (pico_shared hardware configuration 17), not yet tested | `pico-quake2_picocomputer3.uf2` |
| Adafruit Fruit Jam with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) (pico_shared hardware configuration 19) | `pico-quake2_fruitjamtd.uf2` |
| Murmulator M2 with a Pimoroni Pico Plus 2 (pico_shared hardware configuration 13), not yet tested | `pico-quake2_murmulatorm2.uf2` |
| Olimex RP2040-PICO-PC with a Pimoroni Pico Plus 2 (pico_shared hardware configuration 15) | `pico-quake2_olimexpicopc.uf2` |

The second board is the configuration the pico_shared emulators call HW_CONFIG 2, built
on a breadboard or on the [PicoNES printed circuit board](#picones-pcb). It must use a
[Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2), or
another RP2350B module with 8 MB of PSRAM on GPIO 47 and 16 MB of flash; a Raspberry Pi
Pico 2 has no PSRAM and does not work. It is wired as follows:

| Function | GPIO |
|---|---|
| [Adafruit DVI breakout](https://www.adafruit.com/product/4984) | D0+ 12, CK+ 14, D2+ 16, D1+ 18 (and the pins next to them) |
| [Adafruit microSD breakout](https://www.adafruit.com/product/254) | SCK 2, MOSI 3, MISO 4, CS 5 |
| NES/SNES controller port 1 | CLK 6, DATA 7, LATCH 8 |
| NES/SNES controller port 2 | CLK 9, DATA 10, LATCH 11 |
| PCM5100A I2S DAC (optional) | DATA 26, BCK 27, LRCK 28 |
| Serial console (optional) | TX 0, RX 1 |

USB devices are connected to the USB-C port of the Pico Plus 2 through a USB OTG adapter
or Y-cable, which also has to supply the board's power; several devices need a USB hub.
The board draws the most current while the game starts. If a bus-powered hub with several
devices is connected, or a SNES Mouse is also plugged in, the supply may not keep up, and
the board then restarts again and again during start-up. A powered USB hub, or a stronger
supply on the Y-cable, prevents this. Alternatively, connect some of the devices after
the attract demo has started.

### PCB with Waveshare RP2350-PiZero

The third board is a circuit board designed by Liu Szuping
([szuping](https://github.com/szuping)) that carries a
[Waveshare RP2350-PiZero](https://www.waveshare.com/rp2350-pizero.htm) and adds an HDMI
port, an audio jack, two NES/SNES controller ports and a socket for an ESP32 module. The
pico_shared emulators call it HW_CONFIG 18. The PCB design is not yet available; see
[PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero).
Quake II has been tested on this board.

- **PSRAM.** The RP2350-PiZero has no PSRAM unless a chip is soldered on. Quake II needs
  8 MB of PSRAM (chip select on GPIO 47), for example an
  [APS6404L PSRAM chip](https://www.adafruit.com/product/4677); without it, the game
  reports this on the screen and stops. The board has 16 MB of flash memory.
- **Non-Winbond flash.** An RP2350-PiZero with PSRAM and a flash chip from a manufacturer
  other than Winbond, such as Puya, locks up when overclocked, which the game does. The
  flash chip needs a one-time fix first; see
  [PSRAM with a non-Winbond flash chip](https://github.com/PicoPlus-devel/pico-infonesPlus#psram-with-a-non-winbond-flash-chip).
- **Video and sound.** The picture goes out over the HDMI port of the PCB; the mini HDMI
  port of the RP2350-PiZero is not used. Sound plays over HDMI and the audio jack of the
  PCB at the same time.
- **Picture drop-outs.** During play, some TVs and monitors lose the picture for a few
  seconds at a time, while others show it without interruption. This is a limitation of
  the RP2350-PiZero at 384 MHz, the clock the game runs at.
- **USB.** A USB gamepad, keyboard or mouse goes on the PIO-USB port of the
  RP2350-PiZero. A USB hub on that port does not work, so only one USB device can be
  used: a gamepad, or a keyboard. A SNES Mouse in a controller port can be used next to
  it.
- **Controllers.** NES and SNES controllers, and an original SNES Mouse, plug into the two
  controller ports of the PCB. The ESP32 socket is for Bluetooth controllers through
  [BlueRetro](https://github.com/darthcloud/blueretro); remove the module to use the
  controller ports.
- **SD card.** The card goes in the RP2350-PiZero's own card slot.
- **What to flash.** `pico-quake2_pizeroliupcb.uf2`. The firmware for the
  RP2350-PiZero on its own does not work on this PCB.

### Pico Computer 3

The fourth board is the [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3)
(PC3), an RP2350B computer board with an HDMI connector, a microSD card slot, 8 MB of
PSRAM, 16 MB of flash memory, a USB hub and an audio jack. The pico_shared emulators call
it HW_CONFIG 17.

> [!NOTE]
> Quake II has not yet been tested on this board. The pin assignment of the I/O header
> may still change in a future release.

- **Video and sound.** The picture goes out over the HDMI connector. Sound plays over HDMI
  and the audio jack at the same time.
- **USB.** USB gamepads, keyboards and mice go in the USB-A ports, which are behind the
  board's USB hub. Up to three USB devices can be used at the same time.
- **Controllers.** Up to two NES or SNES controllers connect to the external I/O header
  H4. Both ports share the clock and latch lines:

  | | Clock | Latch | Data |
  |:--|:--|:--|:--|
  | Port 1 | GPIO 4 | GPIO 5 | GPIO 6 |
  | Port 2 | GPIO 4 | GPIO 5 | GPIO 7 |

  A SNES Mouse is not supported on this board. A Wii Classic controller connects to I2C0,
  SDA on GPIO 20 and SCL on GPIO 21; see [Wii controllers](#wii-controllers).
- **Serial console.** UART1, TX on GPIO 8 and RX on GPIO 9.
- **LED.** The heartbeat LED on GPIO 25 blinks while level data is copied, when jumper H5
  is set to 1-2.
- **What to flash.** `pico-quake2_picocomputer3.uf2`.

Support for this board in the pico_shared emulators was contributed by
[javavi](https://github.com/javavi).

### Fruit Jam Touch Deck

<img src="docs/images/TouchDeck.jpg" width="400" alt="The Fruit Jam Touch Deck 2.8-inch display (Rev A) on a Fruit Jam">

The fifth board is the Adafruit Fruit Jam with the
[Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) (Rev A), a 320×240
display that plugs onto the Fruit Jam and is used instead of an HDMI screen. The
pico_shared emulators call it HW_CONFIG 19.

- **Video.** The picture is shown on the display of the Touch Deck at its full 320×240
  resolution. There is no HDMI output, and **Video → display** is not offered. The view
  starts at the full screen size instead of 70%.
- **Sound.** The Fruit Jam's speaker plays, or the headphones while they are plugged in.
- **USB.** As on the Fruit Jam: USB gamepads, keyboards and mice go in the two USB-A
  ports.
- **Wii controller.** As on the Fruit Jam; see [Wii controllers](#wii-controllers).
- **Serial console.** The USB-C port of the Fruit Jam appears on a computer as a serial
  port that carries the log messages. The Fruit Jam's UART is not used: the buttons of
  the Touch Deck use its pins.
- The touch screen and the buttons of the Touch Deck are not used.
- **What to flash.** `pico-quake2_fruitjamtd.uf2`.

### Murmulator M2 with a Pico Plus 2

The sixth board is the Murmulator M2, a carrier board for a Pico-shaped RP2350 module with
an HDMI connector, a microSD card slot, a PCM5100A audio DAC, two NES/SNES controller ports
and a Wii controller port. The pico_shared emulators call it HW_CONFIG 13. Quake II needs
16 MB of flash memory and 8 MB of PSRAM, so the module must be a
[Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2) instead of
a Raspberry Pi Pico 2.

> [!NOTE]
> Quake II has not yet been tested on this board.

- **Video and sound.** The picture goes out over the HDMI connector. Sound plays over HDMI
  and the audio jack at the same time. The game starts in DVI mode, as the emulators do on
  this board, and DVI carries no sound to the screen: choose HDMI under
  **Video → display** for sound on the TV (see [Display mode](#display-mode)).
- **USB.** USB gamepads, keyboards and mice go in the USB-C port of the Pico Plus 2 through
  a USB OTG adapter; several devices need a USB hub.
- **Controllers.** Up to two NES or SNES controllers in the controller ports, and a Wii
  Classic controller in the Wii port; see [NES and SNES controllers](#nes-and-snes-controllers)
  and [Wii controllers](#wii-controllers). A SNES Mouse is not supported on this board.
- **Serial console.** None: the UART's pins are used by the Wii port. The start-up
  messages are shown on the screen.
- **What to flash.** `pico-quake2_murmulatorm2.uf2`.

### Olimex RP2040-PICO-PC with a Pico Plus 2

The seventh board is the Olimex RP2040-PICO-PC, a carrier board for a Pico-shaped module
with an HDMI connector, a microSD card slot, a USB-A port, an audio jack and a UEXT
connector. The pico_shared emulators call it HW_CONFIG 15. As on the Murmulator M2, the
module must be a Pimoroni Pico Plus 2.

> [!NOTE]
> A NES or SNES controller on the UEXT connector has not yet been tested.

- **Video and sound.** The picture goes out over the HDMI connector. Sound plays over HDMI
  and the audio jack at the same time, and in DVI mode on the audio jack only. The board
  has no audio DAC: the audio jack is driven by PWM.
- **USB.** USB gamepads, keyboards and mice go in the USB-A port; several devices need a
  USB hub.
- **Controllers.** One NES or SNES controller connects to the UEXT connector; see
  [NES and SNES controllers](#nes-and-snes-controllers). The board has no Wii controller
  port, and a SNES Mouse is not supported on it.
- **Serial console.** None: the UART's pins are the board's PS/2 port, which is not used.
  The start-up messages are shown on the screen.
- **What to flash.** `pico-quake2_olimexpicopc.uf2`.

## PicoNES PCB

The second board can be built on the PicoNES PCB by John Edgar Park instead of a
breadboard, which turns it into a finished console with two controller ports and a case.
The PCB comes in two versions, which differ only in the controller ports: **v2.6** with
NES controller ports and **v2.8** with SNES controller ports. Parts lists, ordering
instructions, assembly notes, the pin assignment and the 3D-printed case are described in
the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md).
The Gerber files of both versions are attached to every
[release](https://github.com/PicoPlus-devel/pico-quake2/releases).

| Design | Picture | Controller ports | Designed by |
|---|---|---|---|
| PicoNES v2.6 | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="240" alt="PicoNES v2.6 with a Pimoroni Pico Plus 2"><br><sub>See note</sub> | 2 × NES | [John Edgar Park](https://twitter.com/johnedgarpark) |
| PicoNES v2.8 | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="240" alt="PicoNES v2.8 with SNES controller ports"><br><sub>See note</sub> | 2 × SNES | [John Edgar Park](https://twitter.com/johnedgarpark) |

> [!NOTE]
> The PicoNES v2.6 and v2.8 are shown with a Pimoroni Pico Plus 2. Quake II needs its
> PSRAM and 16 MB of flash, so no other board can be fitted.

The other designs in the PCB README, the PicoNES Mini and PicoNES Micro, carry boards
without PSRAM and cannot run the game.

> [!NOTE]
> Sellers on AliExpress have copied the PicoNES design and sell ready-made boards. For
> questions about those, contact the seller.

- **Mounting.** The Pimoroni Pico Plus 2 must be mounted on male pin headers, because the
  SP/CE connector on its back prevents it from lying flat. Optional female socket headers,
  soldered into the PCB, let the board be plugged in and swapped without desoldering.
- **Controllers.** On v2.8, SNES controllers plug in directly; on v2.6, NES
  controllers do, and a SNES controller needs a
  [SNES-to-NES adapter cable](https://github.com/PicoPlus-devel/pico-snesPlus/blob/main/snestonescontroller.md),
  one per port. An original SNES Mouse can be used in either port in the same way. See
  [NES and SNES controllers](#nes-and-snes-controllers) for the layout. A USB keyboard,
  mouse or gamepad goes on the Pico Plus 2's USB-C port
  through an OTG adapter or Y-cable (see [Boards](#boards)).
- **Sound.** Over HDMI. The PCB has no place for the optional PCM5100A DAC; its pins are
  used by controller port 2.
- **microSD breakout.** The PCB is laid out for the smaller
  [Adafruit Micro SD SPI or SDIO Card Breakout](https://www.adafruit.com/product/4682),
  which uses the same GPIO as the breakout in the wiring table above.
- **What to flash.** `pico-quake2_adafruitdvisd.uf2`, the same file as for the
  breadboard.

The parts lists and assembly notes are in the PCB README:
[PicoNES v2.6](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v26-nes-controller-ports)
and
[PicoNES v2.8](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v28-snes-controller-ports).

| NES controller ports (v2.6) | SNES controller ports (v2.8) |
|---|---|
| <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="400" alt="PicoNES v2.6 with NES controller ports"> | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="400" alt="PicoNES v2.8 with SNES controller ports"> |

### 3D printed case

Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)) designed an NES-like case
for the v2.6 PCB: [thingiverse.com/thing:6689537](https://www.thingiverse.com/thing:6689537).
It does not fit the v2.8 PCB. Two top covers are available, one with a button that presses
the BOOTSEL button for firmware updates and one without. All parts are shown in the
[PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#3d-printed-case).
For questions about the case, please contact the designer on the Thingiverse page.

> [!IMPORTANT]
> Download the **latest** top cover. The Pimoroni Pico Plus 2 is always mounted on headers
> here, and headers raise the board. Only the newest cover leaves room for the USB cable;
> the older ones assume a Pico soldered flat onto the PCB.

| Top cover | Base |
|---|---|
| <img src="https://github.com/user-attachments/assets/c6205db3-580e-41e9-83e4-66c9534c6519" width="380" alt="Top cover"> | <img src="https://github.com/user-attachments/assets/256bbd1b-b6db-485d-a59c-fd22fd017887" width="380" alt="Base with the PCB fitted"> |

## What you need

- One of the [boards](#boards) above
- A microSD card, formatted FAT32 or exFAT, with about 60 MB of free space
- The game data: the Quake II demo (see [Installing](#installing)), or the `baseq2`
  folder of the full game (untested, see above)
- An HDMI screen, except with the Fruit Jam Touch Deck
- A USB gamepad, or a USB keyboard and preferably a mouse; on the Pico Plus 2 board and
  the RP2350-PiZero PCB, a NES or SNES controller and a SNES Mouse can be used as well,
  on the Pico Computer 3, the Murmulator M2 and the Olimex RP2040-PICO-PC a NES or SNES
  controller, and on the Fruit Jam, the Touch Deck, the Pico Computer 3 and the
  Murmulator M2 a Wii Classic controller
- On the Murmulator M2 and the Olimex RP2040-PICO-PC, a Pimoroni Pico Plus 2 as the module
- Optionally, headphones (Fruit Jam, Touch Deck, RP2350-PiZero PCB, Pico Computer 3,
  Murmulator M2 and Olimex RP2040-PICO-PC) or a PCM5100A DAC (Pico Plus 2 board)

## Installing

1. Download the firmware file for your board (see [Boards](#boards)) and
   `pico-quake2_demo_sdcard.zip` from the
   [releases page](https://github.com/PicoPlus-devel/pico-quake2/releases).
2. Hold the **BOOT** button on the board while connecting it to a computer over USB.
   It appears as a USB drive named `RP2350`.
3. Copy the firmware file onto that drive. The board restarts and shows an error,
   because the game data is not on the card yet.
4. Unpack `pico-quake2_demo_sdcard.zip` to the root of the SD card. This creates the
   folder `roms/quake2`. On Windows, `updateAll.exe` can install the demo instead; see
   [Installing the demo with updateAll](#installing-the-demo-with-updateall).
   To use your own copy of Quake II instead, copy its `baseq2` folder into
   `roms/quake2` on the card.
5. Insert the card, connect the HDMI screen (not on the Touch Deck) and a controller, and
   switch the board on.

The attract demo starts. Pressing any key or button opens the main menu; a new game is
started from **Game**.

The SD card then contains:

```
roms/quake2/license.txt          the licence agreement of the demo
roms/quake2/baseq2/pak0.pak      the game data
roms/quake2/baseq2/players/      player models and skins
roms/quake2/baseq2/config.cfg    settings and key bindings, written by the game
roms/quake2/baseq2/save/         savegames, written by the game
```

### Installing the demo with updateAll

`updateAll.exe`, a program for Windows 10 and 11, is included in the releases of
pico-quake2, among the files at the end of the release page. It runs on a computer with
the SD card inserted: it downloads `pico-quake2_demo_sdcard.zip` from the releases of
this repository and writes the demo, unpacked, into `/roms/quake2`, together with
`license.txt`. It is a single file and needs no installation. The program is not signed,
so Windows may show "Windows protected your PC" the first time it is started; select
**More info**, then **Run anyway**.

1. Start `updateAll.exe`. It selects a removable drive by itself; under **SD card**,
   check that it is the card, or choose another.
2. Untick the entries that are not wanted. updateAll also installs the arcade ROM sets
   and the game data of other applications of this family, such as *Doom* and
   *Duke Nukem 3D*; pico-quake2 needs only **Quake II**. The **Status** column shows
   which entries are already complete on the card.
3. Select **Install**. The demo is a download of about 35 MB.

updateAll is maintained in
[pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), whose SD-card
archive carries it as well. The same installer is also available there as a Python
script, `updateAll.py`, for Linux and macOS, and as a PowerShell script, `updateAll.ps1`.
The [updateAll README](https://github.com/PicoPlus-devel/pico-bootLoader/blob/main/updateAll/README.md)
describes all three and their options.

### The demo data and its licence

The firmware contains no game data. `pico-quake2_demo_sdcard.zip` contains the
unmodified data files of id Software's Quake II demo (version 3.14) and id Software's
licence agreement for the demo (`license.txt`). That agreement permits the demo to be
copied and distributed free of charge and by electronic means only, provided the
agreement accompanies it. It does not permit the demo to be sold, modified or used
commercially. The demo data is not covered by this project's GPL licence. Keep
`license.txt` with the data when copying it.

The full game is not included.

### With pico-bootLoader

Quake II can also be started from the menu of
[pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), which keeps several
applications on one board. It is listed in the bootloader's **Ports** category on every
board above except the Murmulator M2 and the Olimex RP2040-PICO-PC, and the bootloader's
SD-card archive contains its firmware. The game data is
not part of that archive: install it in `roms/quake2` as described above, or with the
updateAll in the archive's `updateAll` folder.

- Quitting the game, or pressing RESET, returns to the bootloader menu.
- Other applications started from the bootloader may overwrite part of the flash memory
  that holds the copied level data. The next load of an affected level is then slow
  again, as on its first load.
- On the Pico Plus 2 board, Quake II takes USB devices on the Pico's own USB port, as
  the bootloader and the emulators do. NES and SNES controllers in the controller ports
  work in all of them.
- The standalone firmware files cannot be started from the bootloader. The bootloader
  version is built with `./<board>-build-forbootloader.sh`, for example
  `./fruitjam-build-forbootloader.sh` (see [Building from source](#building-from-source)),
  and goes in the folder of the board's hardware configuration on the SD card: `/emu/8/`
  for the Fruit Jam, `/emu/2/`, `/emu/18/`, `/emu/17/` or `/emu/19/` for the Touch Deck.

## Controls

A gamepad, a keyboard and a mouse can be used at the same time.

### Gamepad

Buttons are named by their position. The bottom face button is **A** on an Xbox pad and
**Cross** on a PlayStation pad.

| Button | In game | In menus |
|---|---|---|
| D-pad or left stick | move forward and back, turn | navigate |
| Right stick | look around | |
| Bottom face button (A / Cross) | fire | select |
| Right trigger | fire | |
| Right face button (B / Circle) | jump | back |
| Left face button (X / Square) | crouch | |
| Top face button (Y / Triangle) | next weapon | |
| L / R shoulder buttons | strafe left / right | |
| Select / Back, held | the D-pad looks up and down | |
| Left trigger | help computer (objectives) | |
| Start | open the menu | back |

The right stick works on pads that report one, such as Xbox-compatible pads, the
DualShock 4 and the DualSense.

The quit screen asks "Quit? Y/N". The bottom face button answers yes; the right face
button or Start answers no. On a keyboard, **Y** or **Enter** quits, and **N** or
**Esc** returns to the menu.

### NES and SNES controllers

On the Pico Plus 2 board, the RP2350-PiZero PCB and the Murmulator M2, controllers in the
two NES/SNES ports, on the Pico Computer 3 controllers on the I/O header, and on the Olimex
RP2040-PICO-PC a controller on the UEXT connector, work like a USB gamepad with the same
buttons. A SNES controller's buttons sit in the same positions as on the
table above: **B** fires, **A** jumps, **Y** crouches, **X** selects the next weapon and
**L** / **R** strafe. On a NES controller, **B** fires and selects in menus, and **A**
jumps and goes back. Some SNES controllers are only recognised once **A**, **X**, **L**
or **R** has been pressed; until then, **B** and **Y** act as a NES controller's **A**
and **B**.

An original SNES Mouse can be used instead of, or together with, a USB mouse, on the Pico
Plus 2 board and the RP2350-PiZero PCB. It plugs into either port (on the v2.6 board through a SNES-to-NES adapter cable), and a
controller can be used in the other port at the same time. Its left button fires and its
right button strafes, as on a USB mouse. The mouse has a low resolution, so its movement
is accelerated: slow movements turn the view in small steps for aiming, fast movements
turn it about as far as a USB mouse does. The mouse speed setting in **Options** applies
to it as well.

### Wii controllers

On the Fruit Jam, the Fruit Jam Touch Deck, the Pico Computer 3 and the Murmulator M2, a
Wii Classic Controller or Classic Controller Pro, or a NES or SNES Classic Mini controller, works like
a USB gamepad with the same buttons. Its buttons sit in the same positions as on a SNES
controller: **b** fires, **a** jumps, **y** crouches, **x** selects the next weapon,
**L** / **R** (or **ZL** / **ZR**) strafe, **−** is Select and **+** is Start. The
controller connects to I2C0, SDA on GPIO 20 and SCL on GPIO 21: on the Fruit Jam through
its STEMMA QT connector and an adapter such as the
[Adafruit Wii Nunchuck Adapter](https://www.adafruit.com/product/4836), on the Pico
Computer 3 on the I/O header. On the Murmulator M2 it goes in the board's Wii port (I2C0,
SDA on GPIO 0 and SCL on GPIO 1). It can be plugged in and out while the game runs.

### Keyboard and mouse

These are the standard Quake II bindings, with two changes: the player always runs
(hold **Shift** to walk), and the mouse always looks around, including up and down.
Bindings can be changed in **Options → Customize controls**.

| Action | Key |
|---|---|
| Move forward / back | **↑** / **↓** |
| Turn left / right | **←** / **→** |
| Strafe left / right | **,** / **.** |
| Strafe with the arrow keys (held) | **Alt** |
| Jump, swim up | **Space** |
| Crouch, swim down | **C** |
| Walk (held) | **Shift** |
| Look up / down | **A** / **Z** |
| Centre the view | **End** |
| Fire | **Ctrl** or left mouse button |
| Select a weapon | **1** to **0** |
| Next weapon | **/** or mouse wheel down |
| Previous weapon | mouse wheel up |
| Show the inventory | **Tab** |
| Previous / next inventory item | **[** / **]** |
| Use the inventory item | **Enter** |
| Drop the inventory item | **Backspace** |
| Strafe with the mouse (held) | right mouse button |
| Move forward | middle mouse button |

| Key | Function |
|---|---|
| **Escape** | menu |
| **F1** | help computer |
| **F2** / **F3** | save / load menu |
| **F4** | key bindings menu |
| **F6** / **F9** | quick save / quick load |
| **F10** | quit, which restarts the board |
| **=** / **-** | enlarge / reduce the view |
| **`** | console |
| **Pause** | pause |

### Settings

The view size (**screen size**), the **brightness** and the [display mode](#display-mode)
(**display**) are set in the **Video** menu. Only these three entries of that menu apply
to the board; leave the others unchanged. The view
starts at 70% of the screen to keep the frame rate up (on the Fruit Jam Touch Deck at the
full screen), and the brightness starts above the original game's default. The screen size
is kept in `config.cfg` once a setting has been changed, so a card used on both an HDMI
board and the Touch Deck starts both at the same size from then on.

Settings and key bindings are saved to the SD card when the menu is closed.

To show the frame rate, open the console with **`** and enter `cg_drawfps 1`.

## Saving and loading

With a gamepad: press **Start**, select **Game → Save game**, choose a slot and press
the bottom face button. Loading works the same way through **Game → Load game**.

With a keyboard, **F2** and **F3** open the same menus, and **F6** and **F9** save and
load the quick save slot.

Savegames are written to `roms/quake2/baseq2/save/` on the SD card.

## Sound

Sound plays over HDMI. On the Fruit Jam Touch Deck it plays on the Fruit Jam's speaker,
or on the headphones while they are plugged in.

- **Fruit Jam:** while headphones are plugged into the headphone jack, sound plays there
  instead. In HDMI mode the board's speaker is not used.
- **Pico Plus 2 board:** if a PCM5100A DAC is fitted, sound plays over HDMI and the DAC
  at the same time.
- **RP2350-PiZero PCB:** sound plays over HDMI and the audio jack of the PCB at the same
  time.
- **Pico Computer 3:** sound plays over HDMI and the audio jack at the same time.
- **Murmulator M2:** sound plays over HDMI and the audio jack at the same time.
- **Olimex RP2040-PICO-PC:** sound plays over HDMI and the audio jack at the same time.
  The audio jack is driven by PWM.

## Display mode

The Fruit Jam Touch Deck has no HDMI connector, so this setting is not offered there.

The HDMI connector sends either an HDMI or a DVI signal. HDMI carries picture and sound.
DVI carries the picture only and is meant for monitors and TVs that do not accept an HDMI
signal; the sound then plays on the board's own audio output: on the Fruit Jam the
speaker, or the headphones while they are plugged in, on the Pico Plus 2 board the
PCM5100A DAC if one is fitted, and on the RP2350-PiZero PCB, the Pico Computer 3, the
Murmulator M2 and the Olimex RP2040-PICO-PC the audio jack.

The mode is set under **Video → display**. The picture switches at once, and the choice is
stored in `/settings_QUAKE2.dat` on the SD card. Without a stored choice the game starts
in HDMI, on the Murmulator M2 in DVI.

From [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) v0.10 on, a game
started from the bootloader uses the display mode set in the bootloader's menu (`DISPLAY=` in
`/boot.txt`) instead. A change made in the game then applies until the next start. Older
bootloader versions do not know the `DISPLAY=` key: with it in `/boot.txt` they stop with
"BOOT.TXT INVALID".

## When something goes wrong

Errors are shown on the screen:

```
              FATAL ERROR

*** FATAL ERROR ***
baseq2/pak0.pak not found in
/roms/quake2.
Copy the baseq2 folder of Quake II
(or of the shareware demo) there.

Press RESET or power-cycle the board.
```

The board then stops, so the message stays readable.

| Message | Cause |
|---|---|
| No SD card | The card is not inserted, or not formatted FAT32 or exFAT |
| `/roms/quake2` not found on the SD card | The folder is missing or has a different name |
| `baseq2/pak0.pak` not found | The game data is not on the card, or not in `roms/quake2/baseq2` |
| No PSRAM found, or PSRAM too small | The board does not have 8 MB of PSRAM |
| This level's assets do not fit in the flash asset cache | The board has less than 16 MB of flash memory |
| Any other message | An error in the game itself; please report it with the text on the screen |

## Building from source

```sh
export PICO_SDK_PATH=/path/to/pico-sdk
export PICO_PIO_USB_PATH=/path/to/Pico-PIO-USB
./fruitjam-build.sh          # -> build_fruitjam/src/pico/quake2.uf2
./adafruitdvisd-build.sh     # -> build_adafruitdvisd/src/pico/quake2.uf2
./pizeroliupcb-build.sh      # -> build_pizeroliupcb/src/pico/quake2.uf2
./picocomputer3-build.sh     # -> build_picocomputer3/src/pico/quake2.uf2
./fruitjamtd-build.sh        # -> build_fruitjamtd/src/pico/quake2.uf2 (Touch Deck)
./murmulatorm2-build.sh      # -> build_murmulatorm2/src/pico/quake2.uf2
./olimexpicopc-build.sh      # -> build_olimexpicopc/src/pico/quake2.uf2
./buildAll.sh                # every release file -> releases/

# pico-bootLoader versions
./fruitjam-build-forbootloader.sh       # -> build_bl_fruitjam/src/pico/quake2.uf2
./adafruitdvisd-build-forbootloader.sh  # -> build_bl_adafruitdvisd/src/pico/quake2.uf2
./pizeroliupcb-build-forbootloader.sh   # -> build_bl_pizeroliupcb/src/pico/quake2.uf2
./picocomputer3-build-forbootloader.sh  # -> build_bl_picocomputer3/src/pico/quake2.uf2
./murmulatorm2-build-forbootloader.sh   # -> build_bl_murmulatorm2/src/pico/quake2.uf2
./olimexpicopc-build-forbootloader.sh   # -> build_bl_olimexpicopc/src/pico/quake2.uf2
```

Design notes, debugging tools and measurements are in [TECHNICAL.md](TECHNICAL.md).

## Credits

- Ported by Frank Hoedemakers
- Quake II engine and game code by id Software, released under the GNU GPL version 2;
  this port starts from [quake2generic](https://github.com/ozkl/quake2generic) by ozkl
- Board drivers from [pico_shared](https://github.com/PicoPlus-devel/pico_shared),
  including [PicoHDMI](https://github.com/fliperama86/pico_hdmi) by fliperama86 and
  the PSRAM setup from [PicoPlusPsram](https://github.com/AndrewCapon/PicoPlusPsram) by
  Andrew Capon
- USB host: [TinyUSB](https://github.com/hathach/tinyusb),
  [Pico-PIO-USB](https://github.com/sekigon-gonnoc/Pico-PIO-USB) by sekigon-gonnoc and
  [tusb_xinput](https://github.com/Ryzee119/tusb_xinput) by Ryan Wendland
- [FatFs](http://elm-chan.org/fsw/ff/) by ChaN, and the
  [TLSF](https://github.com/mattconte/tlsf) allocator by Matthew Conte

### Use of AI

This port was developed with an AI coding assistant,
[Claude Code](https://claude.com/claude-code) by Anthropic. Most of the code written for
the port, the changes to the Quake II engine, the test tools, this documentation and the
screenshots were produced by Claude Code, working under the direction of Frank
Hoedemakers, who made the main design choices and tested the firmware on the Fruit Jam
and the Pico Plus 2 board.

## Licence

The source code is licensed under the GNU General Public License version 2; see
[LICENSE](LICENSE). The components in `3rdparty/` keep their own licences. The Quake II
demo data in the release is covered by id Software's demo licence agreement, as
described [above](#the-demo-data-and-its-licence).

Quake II © 1997 id Software, Inc. This project is not affiliated with or endorsed by
id Software.
