#include "display.h"
#include <stdio.h>
#include <string.h>

void display_clear(Display *d) {
    memset(d->buffer, 0, DISPLAY_BUF_SIZE);
}

void display_set_pixel(Display *d, int x, int y, int on) {
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT) {
        return; /* silently clip - never write outside the fixed buffer */
    }
    int page = y / 8;
    int bit  = y % 8;
    size_t idx = (size_t)page * DISPLAY_WIDTH + (size_t)x;

    if (on) {
        d->buffer[idx] |= (uint8_t)(1u << bit);
    } else {
        d->buffer[idx] &= (uint8_t)~(1u << bit);
    }
}

int display_get_pixel(const Display *d, int x, int y) {
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT) {
        return 0;
    }
    int page = y / 8;
    int bit  = y % 8;
    size_t idx = (size_t)page * DISPLAY_WIDTH + (size_t)x;
    return (d->buffer[idx] >> bit) & 0x1;
}

void display_dump_ascii(const Display *d) {
    for (int y = 0; y < DISPLAY_HEIGHT; y++) {
        for (int x = 0; x < DISPLAY_WIDTH; x++) {
            putchar(display_get_pixel(d, x, y) ? '#' : '.');
        }
        putchar('\n');
    }
}
