// q2_lcd.h -- the ILI9341 SPI LCD of the Adafruit Fruit Jam Touch Deck (Q2_LCD), in
// place of HSTX HDMI. See q2_lcd.c.

#ifndef Q2_LCD_H
#define Q2_LCD_H

#include <stddef.h>
#include <stdint.h>

// Brings up the panel and launches core1 on the given stack. Core1 then runs the
// LCD's interrupts and a steady 60 Hz tick, which calls vsync_cb at every vertical
// blank as the HDMI driver does, and calls the background task in its main loop.
void	q2_lcd_init (void (*vsync_cb) (void), uint32_t *core1_stack, size_t core1_stack_bytes);
// The function core1's main loop calls (NULL: none), as video_output_set_background_task.
void	q2_lcd_set_background_task (void (*task) (void));
// Shows the 320x240 8bpp frame fb through lut (256 RGB565 colours) from the next send
// on, and starts that send. Returns once no send reads the previous frame or palette
// any more, so they may be written again.
void	q2_lcd_show (const uint8_t *fb, const uint16_t *lut);

#endif
