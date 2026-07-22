/*
 * text_renderer.h - Zero-allocation text rendering onto Display
 *
 * Draws strings from the static 5x7 font table directly onto a Display
 * framebuffer. No malloc/free, no dynamic buffers of any kind — every
 * function here operates on caller-owned, fixed-size memory only, which
 * is the standard constraint for firmware running on a bare-metal MCU
 * with no heap (or a heap you deliberately avoid touching per-frame).
 */
#ifndef TEXT_RENDERER_H
#define TEXT_RENDERER_H

#include "display.h"

/* Draws `text` at pixel origin (x, y), top-left anchored, using the
 * static 5x7 font at 1x scale. Returns the pixel width consumed
 * (characters * 6, i.e. 5 wide + 1 space), so callers can chain draws
 * or center text without a separate measurement pass. */
int text_draw(Display *d, int x, int y, const char *text);

/* Convenience: width in pixels a string of length `len` would occupy
 * at 1x scale, without touching the display. */
int text_measure(const char *text);

/* Stateful horizontal scroll helper for marquee-style status lines.
 * Call text_scroll_step() once per frame/tick; it advances an internal
 * offset and redraws the given row band. Uses only the fields inside
 * the caller-provided ScrollState struct - no hidden globals, no heap. */
typedef struct {
    int offset;         /* current scroll offset in pixels */
    int text_width;     /* cached width of the string, set on first use */
    int initialized;
} ScrollState;

void text_scroll_reset(ScrollState *s);

/* Renders one frame of a left-scrolling marquee for `text` on row `y`,
 * wrapping around once the text has fully scrolled off. */
void text_scroll_step(Display *d, ScrollState *s, int y, const char *text);

#endif /* TEXT_RENDERER_H */
