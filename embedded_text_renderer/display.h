/*
 * display.h - Simulated 128x64 monochrome display driver
 *
 * Models a typical small OLED/LCD (e.g. SSD1306-class) framebuffer:
 * 128 columns x 64 rows, 1 bit per pixel, packed 8 rows per byte
 * ("page" addressing), exactly like the real hardware protocol.
 *
 * Total footprint: 128 * 64 / 8 = 1024 bytes — a fixed, compile-time
 * sized static array. There is NO malloc/free anywhere in this module,
 * which matters on MCUs with only a few KB of RAM and no heap at all.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define DISPLAY_WIDTH   128
#define DISPLAY_HEIGHT  64
#define DISPLAY_PAGES   (DISPLAY_HEIGHT / 8)   /* 8 pages of 8 rows each */
#define DISPLAY_BUF_SIZE (DISPLAY_WIDTH * DISPLAY_PAGES) /* 1024 bytes */

typedef struct {
    uint8_t buffer[DISPLAY_BUF_SIZE]; /* static, fixed-size, no heap use */
} Display;

/* Clears the entire framebuffer to off (0). */
void display_clear(Display *d);

/* Sets or clears a single pixel. Out-of-range coordinates are ignored
 * (defensive bound-check, common requirement for embedded display
 * drivers that must never write outside their fixed buffer). */
void display_set_pixel(Display *d, int x, int y, int on);
int  display_get_pixel(const Display *d, int x, int y);

/* Renders the framebuffer to stdout as ASCII art ('#' = on, '.' = off)
 * so the demo is visible without real hardware. In a real embedded
 * target this function is replaced by an SPI/I2C flush routine that
 * pushes `buffer` straight to the panel controller. */
void display_dump_ascii(const Display *d);

#endif /* DISPLAY_H */
