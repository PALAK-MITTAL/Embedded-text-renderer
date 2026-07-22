# Embedded Text Renderer (128x64 Monochrome Display Simulator)

A zero-heap-allocation text rendering pipeline for a simulated 128x64
1-bit-per-pixel display — the kind of small OLED/LCD (e.g. SSD1306-class)
commonly driven by MCUs with only a few KB of RAM. Written to mirror the
real constraints of embedded firmware, not just to "work on a laptop."

## Why this exists

Most "text renderer" toy projects reach for `malloc` without thinking
about it. On a bare-metal target with no heap — or a heap you deliberately
avoid touching in a real-time render loop — that's not an option. This
project is built entirely around that constraint:

- **No dynamic allocation anywhere.** The framebuffer, the font table,
  and all scroll/render state are fixed-size, statically or stack
  allocated. `grep -R malloc .` returns nothing.
- **Bit-packed framebuffer**, matching real display-controller memory
  layout (page/column addressing, 8 rows packed per byte) — total size
  is a compile-time constant: `128 * 64 / 8 = 1024 bytes`.
- **Bounds-checked pixel writes.** `display_set_pixel()` silently clips
  out-of-range coordinates instead of corrupting adjacent memory — a
  hard requirement when your "canvas" is a fixed hardware buffer, not a
  resizable heap object.
- **Platform-independent core.** `display.c`/`text_renderer.c` use only
  the C standard library (`<string.h>`, `<stdint.h>`) — no OS calls, no
  external dependencies — so the same code can compile for x86 (this
  demo) or an ARM Cortex-M target with zero changes to the rendering
  logic itself.

## Features

- Static 5x7 bitmap font (shared with the companion `bitmap_font_rasterizer`
  project) rendered directly into the packed framebuffer.
- `text_draw()` / `text_measure()` for basic label rendering and layout.
- A stateful, allocation-free horizontal marquee/scroll helper
  (`ScrollState` + `text_scroll_step()`) for status-line style UIs —
  common on small embedded displays showing device status, IP address,
  sensor readings, etc.
- ASCII-art framebuffer dump (`display_dump_ascii`) so the whole thing is
  visually verifiable without any real hardware — swap that one function
  for an I2C/SPI flush and the rest of the code is unchanged on real
  silicon.

## Building & running

```bash
make          # builds ./embedded_text_renderer
make run
make clean
```

No dependencies beyond `gcc` and libc.

## What it demonstrates (mapped to JD requirements)

| Requirement                     | Where it shows up                                   |
|----------------------------------|-------------------------------------------------------|
| Memory optimization              | Fixed 1024-byte framebuffer, zero heap use            |
| Platform-independent coding      | No OS/hardware calls in the rendering core            |
| Complexity analysis              | `text_draw` is O(n) in string length; scroll step is O(1) amortized per frame |
| Embedded displays / bringing text to life | Direct simulation of a real OLED-class panel's memory model |

## Possible extensions

- Port `display_dump_ascii()`'s hardware-facing counterpart to a real
  I2C SSD1306 driver (this is the only file that would need to change).
- Add vertical scrolling / paging for longer status messages.
- Add a dirty-rectangle tracker so only changed regions get flushed to
  the physical display, cutting I2C/SPI traffic.
