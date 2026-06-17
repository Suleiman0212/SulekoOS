#include "gfx/psf.h"
#include "gfx/fb.h"

void psf_render_char(PSF_Font *font, unsigned char *font_file, char ch, int cx,
                     int cy, uint32_t fg, uint32_t bg, int scale) {
  unsigned char *glyph = (unsigned char *)font_file + font->headersize +
                         (unsigned char)ch * font->bytesperglyph;

  for (int y = 0; y < font->height; y++) {
    for (int x = 0; x < font->width; x++) {
      int byte_idx = x / 8;
      int bit_mask = 0x80 >> (x % 8);

      uint32_t color =
          (glyph[y * ((font->width + 7) / 8) + byte_idx] & bit_mask) ? fg : bg;

      for (int sy = 0; sy < scale; sy++)
        for (int sx = 0; sx < scale; sx++)
          fb_put_pixel(cx * font->width * scale + x * scale + sx,
                       cy * font->height * scale + y * scale + sy, color);
    }
  }
}
