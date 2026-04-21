#include "psf.h"

uint16_t *unicode;

void psf_init(unsigned char *file, unsigned int file_size) {
  uint16_t glyph = 0;
  PSF_Font *font = (PSF_Font *)file;
  if (font->flags == 0) {
    unicode = 0;
    return;
  }

  char *s = (char *)((unsigned char *)&file + font->headersize +
                     font->numglyph * font->bytesperglyph);

  // unicode = calloc
}
