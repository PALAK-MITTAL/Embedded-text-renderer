#include "text_renderer.h"
#include "font5x7.h"

#define GLYPH_ADVANCE (FONT_WIDTH + 1) /* 5px glyph + 1px gap */

static void draw_glyph(Display *d, int origin_x, int origin_y,
                        const uint8_t *glyph) {
    for (int col = 0; col < FONT_WIDTH; col++) {
        uint8_t bits = glyph[col];
        for (int row = 0; row < FONT_HEIGHT; row++) {
            if ((bits >> row) & 0x1) {
                display_set_pixel(d, origin_x + col, origin_y + row, 1);
            }
        }
    }
}

int text_draw(Display *d, int x, int y, const char *text) {
    int cursor_x = x;
    for (const char *p = text; *p; p++) {
        const uint8_t *glyph = font5x7_get_glyph(*p);
        draw_glyph(d, cursor_x, y, glyph);
        cursor_x += GLYPH_ADVANCE;
    }
    return cursor_x - x;
}

int text_measure(const char *text) {
    int len = 0;
    for (const char *p = text; *p; p++) len++;
    return len > 0 ? (len * GLYPH_ADVANCE - 1) : 0;
}

void text_scroll_reset(ScrollState *s) {
    s->offset = 0;
    s->text_width = 0;
    s->initialized = 0;
}

void text_scroll_step(Display *d, ScrollState *s, int y, const char *text) {
    if (!s->initialized) {
        s->text_width = text_measure(text);
        s->offset = DISPLAY_WIDTH; /* start just off the right edge */
        s->initialized = 1;
    }

    /* Draw the string at the current offset; once it has scrolled
     * fully past the left edge, wrap back to the right so the marquee
     * loops forever without ever reallocating anything. */
    text_draw(d, s->offset, y, text);

    s->offset -= 1;
    if (s->offset < -s->text_width) {
        s->offset = DISPLAY_WIDTH;
    }
}
