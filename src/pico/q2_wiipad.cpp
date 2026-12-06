// q2_wiipad.cpp -- Wii extension controllers over I2C (NES Classic Mini, SNES
// Classic Mini, Wii Classic Controller (Pro)), on top of pico_shared's wiipad
// driver (3rdparty/pico_shared_drivers/wiipad).
//
// From pico-duke3D's duke_wiipad.cpp, with one difference. Quake II reads its
// other pads in the USB timer interrupt (q2_usb.cpp), but a Wii read blocks for
// about 400 us, the connect handshake sleeps for 200 ms, and on the Fruit Jam the
// pad shares its I2C bus with the TLV320 codec, which q2_audio.c drives from the
// main loop. So the pad is read from the main loop as well (q2_wiipad_poll, at
// most every 10 ms), where it can never interleave with the codec, and the timer
// merges the last result (q2_wiipad_buttons) like a NES/SNES port.
//
// The buttons go on the io::GamePadState::Button bits of their namesakes, so a
// Wii pad acts exactly like the USB pad with the same buttons (q2_input.c names
// them by position). A NES Classic Mini only sets A and B.
//
// A pad plugged in after boot is picked up by retrying the handshake once a
// second: a probe without a pad NACKs in about 300 us, a successful one costs
// 200 ms once.
//
// Boards with WII_PIN_SDA -1 in their header get empty functions.

#include <stdio.h>

#include "pico/stdlib.h"

#include "q2_input.h"

#if defined(WII_PIN_SDA) && WII_PIN_SDA >= 0 && defined(WII_PIN_SCL) && WII_PIN_SCL >= 0

#include "hardware/gpio.h"

#include "wiipad.h"
#include "gamepad.h"
#include "i2c_bus_recovery.h"
#include "audio_i2s.h"		// PICO_AUDIO_I2S_DRIVER_TLV320

#ifndef Q2_AUDIO_I2S_DRIVER
#define Q2_AUDIO_I2S_DRIVER	PICO_AUDIO_I2S_DRIVER_TLV320	// as q2_audio.c
#endif

// The Fruit Jam's codec is on the same SDA/SCL as the Wii port, and its reset
// pin keeps it out of the way while the pad is brought up.
#if Q2_AUDIO_I2S_DRIVER == PICO_AUDIO_I2S_DRIVER_TLV320 && \
	defined(PICO_AUDIO_I2S_RESET_PIN) && PICO_AUDIO_I2S_RESET_PIN >= 0
#define SHARES_DAC_BUS	1
#else
#define SHARES_DAC_BUS	0
#endif

#define MIN_POLL_US		10000		// the engine samples input once per frame
#define RECONNECT_US	1000000

static volatile uint32_t	buttons;	// io bits of the last read

// wiipad_read order: bit 0 A, 1 B, 2 Select, 3 Start, 4-7 up, down, left, right,
// 8 X, 9 Y, 10 L, 11 R
static uint32_t to_buttons (uint16_t w)
{
	using Button = io::GamePadState::Button;
	uint32_t	b = 0;

	if (w & 0x0001) b |= Button::A;
	if (w & 0x0002) b |= Button::B;
	if (w & 0x0004) b |= Button::SELECT;
	if (w & 0x0008) b |= Button::START;
	if (w & 0x0010) b |= Button::UP;
	if (w & 0x0020) b |= Button::DOWN;
	if (w & 0x0040) b |= Button::LEFT;
	if (w & 0x0080) b |= Button::RIGHT;
	if (w & 0x0100) b |= Button::X;
	if (w & 0x0200) b |= Button::Y;
	if (w & 0x0400) b |= Button::L;
	if (w & 0x0800) b |= Button::R;
	return b;
}

void q2_wiipad_init (void)
{
#if SHARES_DAC_BUS
	// As pico-infonesPlus (initVintageControllers) and pico-duke3D: an
	// uninitialised SNES Classic Mini pad attached at power-on holds the shared
	// bus, and every codec transaction then times out. Clear the bus, give an
	// attached pad its init so it goes quiet, and clear again, with the codec held
	// in reset; audio_i2s_setup (SNDDMA_Init) releases it later.
	gpio_init (PICO_AUDIO_I2S_RESET_PIN);
	gpio_put (PICO_AUDIO_I2S_RESET_PIN, 0);
	gpio_set_dir (PICO_AUDIO_I2S_RESET_PIN, GPIO_OUT);
	i2c_bus_clear (WII_PIN_SDA, WII_PIN_SCL, "pad-preinit");
	wiipad_begin ();
	i2c_bus_clear (WII_PIN_SDA, WII_PIN_SCL, "pre-DAC");
#else
	wiipad_begin ();
#endif
	printf ("q2_wiipad: Wii port on GPIO %d/%d, %s\n", WII_PIN_SDA, WII_PIN_SCL,
		wiipad_is_connected () ? "pad found" : "no pad yet");
}

void q2_wiipad_poll (void)
{
	static uint64_t	last_poll, last_try;
	uint64_t		now = time_us_64 ();

	if (now - last_poll < MIN_POLL_US)
		return;
	last_poll = now;
	if (!wiipad_is_connected ())
	{
		buttons = 0;
		if (now - last_try < RECONNECT_US)
			return;
		last_try = now;
		// i2c_init again on the codec's bus: safe, the codec is only driven from
		// this same main loop
		wiipad_begin ();
		if (!wiipad_is_connected ())
			return;
		printf ("q2_wiipad: pad connected\n");
	}
	buttons = to_buttons (wiipad_read ());
}

uint32_t q2_wiipad_buttons (void)
{
	return buttons;
}

void q2_wiipad_shutdown (void)
{
	// Only when a pad answered: wiipad_end deinits the I2C instance, which on the
	// Fruit Jam is the codec's too. A pad left initialised across a watchdog
	// reset has been seen to hang the next boot (pico-infonesPlus, pico-duke3D).
	if (wiipad_is_connected ())
		wiipad_end ();
}

#else

void q2_wiipad_init (void)
{
}

void q2_wiipad_poll (void)
{
}

uint32_t q2_wiipad_buttons (void)
{
	return 0;
}

void q2_wiipad_shutdown (void)
{
}

#endif
