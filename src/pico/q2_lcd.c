// q2_lcd.c -- the picture on the ILI9341 SPI LCD of the Adafruit Fruit Jam Touch Deck
// (Q2_LCD), in place of the HSTX HDMI output.
//
// The display is driven by the scan-out engine of pico_shared's standalone ili9341
// driver (3rdparty/pico_shared_drivers/drivers/ili9341). Core1 runs its interrupts and
// a steady 60 Hz tick that stands in for the HDMI vertical sync, and core1's main loop
// runs the audio pump as on HDMI (q2_audio.c). The panel shows the engine's 320x240
// 8bpp frame one to one, through a 256-entry RGB565 palette.
//
// The engine draws into one of two framebuffers while the panel is sent the other
// (q2_display.c). The panel is driven in ON_DEMAND mode: a frame is sent once when it is
// shown (q2_lcd_show), and the panel is never sent a frame that is still being drawn,
// so the picture does not tear. Between frames, such as while the boot console is up,
// the engine sends the frame again by itself every 100 ms.
//
// All of it runs from SRAM on core1, so the asset cache can write flash while the
// picture stays up (q2_flash.c).

#include <stdio.h>

#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "hardware/dma.h"

#include "ili9341.h"
#include "ili9341_scan.h"
#include "ili9341_tick.h"

#include "q2_lcd.h"

#ifndef LCD_SPI_MAX_HZ
#define LCD_SPI_MAX_HZ		62500000
#endif
#ifndef LCD_SPI_READ_HZ
#define LCD_SPI_READ_HZ		6000000
#endif
#ifndef LCD_SPI_MODE
// mode 3: the PL022 sends 16-bit words back to back only with SPH=1
#define LCD_SPI_MODE		3
#endif
#ifndef LCD_FLIP_X
#define LCD_FLIP_X			0
#endif
#ifndef LCD_FLIP_Y
#define LCD_FLIP_Y			0
#endif
#ifndef LCD_PIN_HOLD_HIGH
#define LCD_PIN_HOLD_HIGH	-1
#endif
// Panel refresh calibrated to 60.000 Hz, and a "vertical blank" as long as the one of
// 640x480 HDMI (45 of 525 lines).
#define LCD_FRAME_MHZ		60000
#define LCD_VBLANK_US		1430

#define FB_W	320
#define FB_H	240

static void		(*volatile bg_task) (void);
static void		(*vsync) (void);
static uint		dma_ch;

// the tick, in an interrupt on core1
static void __not_in_flash_func(on_tick) (bool vblank_start)
{
	if (vblank_start && vsync)
		vsync ();
}

static void __not_in_flash_func(core1_run) (void)
{
	lcd_tick_start (on_tick, LCD_VBLANK_US);
	lcd_scan_core_start (dma_ch);
	for (;;)
	{
		void	(*task) (void) = bg_task;

		if (task)
			task ();
	}
}

void q2_lcd_init (void (*vsync_cb) (void), uint32_t *core1_stack, size_t core1_stack_bytes)
{
	const ili9341_config_t	c =
	{
		.spi = LCD_SPI,
		.pin_sck = LCD_PIN_SCK,
		.pin_mosi = LCD_PIN_MOSI,
		.pin_miso = LCD_PIN_MISO,
		.pin_cs = LCD_PIN_CS,
		.pin_dc = LCD_PIN_DC,
		.pin_rst = LCD_PIN_RST,
		.pin_bl = LCD_PIN_BL,
		.pin_hold_high = LCD_PIN_HOLD_HIGH,
		.write_hz = LCD_SPI_MAX_HZ,
		.read_hz = LCD_SPI_READ_HZ,
		.spi_mode = LCD_SPI_MODE,
		.flip_x = LCD_FLIP_X,
		.flip_y = LCD_FLIP_Y,
	};
	const ili9341_info_t	*info;

	ili9341_init (&c, LCD_FRAME_MHZ);
	lcd_scan_init ();
	lcd_scan_set_mode (LCD_SCAN_ON_DEMAND);
	// claimed here, on core0; lcd_scan_core_start takes a claimed channel as it is
	dma_ch = (uint)dma_claim_unused_channel (true);
	vsync = vsync_cb;
	multicore_launch_core1_with_stack (core1_run, core1_stack, core1_stack_bytes);
	info = ili9341_get_info ();
	printf ("q2_display: LCD 320x240 up (ILI9341, %lu Hz SPI, %lu.%03lu Hz refresh)\n",
		(unsigned long)info->write_hz, (unsigned long)(info->frame_mhz / 1000),
		(unsigned long)(info->frame_mhz % 1000));
}

void q2_lcd_set_background_task (void (*task) (void))
{
	bg_task = task;
}

// A new view makes the engine send the whole screen once (it clears whatever lies
// outside the view, and this view is the whole screen), so no present is needed: one
// on top would send the frame a second time. _sync returns once the previous view is
// no longer read; when its send has not started yet, the new view takes its place.
void q2_lcd_show (const uint8_t *fb, const uint16_t *lut)
{
	const lcd_source_t	src =
	{
		.base = fb,
		.stride = FB_W,
		.w = FB_W,
		.h = FB_H,
		.fmt = LCD_FMT_IDX8,
		.lut = lut,
		.rowmap = NULL,
	};
	const lcd_rect_t	dst = { 0, 0, ILI9341_WIDTH, ILI9341_HEIGHT };

	lcd_scan_set_view_sync (&src, &dst);
}
