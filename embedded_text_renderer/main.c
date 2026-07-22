/*
 * main.c - demo driver for the embedded text renderer.
 *
 * Simulates a 128x64 monochrome display and renders:
 *   1. A static two-line status screen.
 *   2. A scrolling marquee line, advanced for a fixed number of frames.
 *
 * Every frame is printed as ASCII art so the whole thing runs and is
 * visible without any real display hardware attached. On an actual
 * MCU, display_dump_ascii() would be replaced by an I2C/SPI flush of
 * `Display.buffer` straight to the panel controller - the rendering
 * code above it is untouched either way.
 */
#include "display.h"
#include "text_renderer.h"

#include <stdio.h>

/* Everything here is either a local stack variable or file-scope
 * static storage - there is no malloc/free anywhere in this program. */
static Display g_display;

static void render_static_screen(void) {
    display_clear(&g_display);
    text_draw(&g_display, 0, 0, "MONOTYPE");
    text_draw(&g_display, 0, 10, "DEVICE OK");
    display_dump_ascii(&g_display);
}

static void render_scroll_demo(int frames) {
    ScrollState scroll;
    text_scroll_reset(&scroll);

    for (int i = 0; i < frames; i++) {
        display_clear(&g_display);
        text_draw(&g_display, 0, 0, "STATUS:");
        text_scroll_step(&g_display, &scroll, 20, "LOW MEMORY FOOTPRINT DEMO -- ");
        printf("\n--- frame %d (scroll offset=%d) ---\n", i, scroll.offset);
        display_dump_ascii(&g_display);
    }
}

int main(void) {
    printf("Static screen:\n");
    render_static_screen();

    printf("\nFramebuffer size: %d bytes (fixed, compile-time)\n",
           DISPLAY_BUF_SIZE);

    printf("\nScrolling marquee demo (5 frames):\n");
    render_scroll_demo(5);

    return 0;
}
