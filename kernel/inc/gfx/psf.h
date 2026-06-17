#pragma once

#include <stdint.h>

#define PSF_FONT_MAGIC 0x864ab572

typedef struct {
  uint32_t magic;
  uint32_t version;
  uint32_t headersize;
  uint32_t flags;
  uint32_t numglyph;
  uint32_t bytesperglyph;
  uint32_t height;
  uint32_t width;
} PSF_Font;

static PSF_Font *psf_load(unsigned char *file) { return (PSF_Font *)file; }
void psf_render_char(PSF_Font *font, unsigned char *font_file, char ch, int cx,
                     int cy, uint32_t fg, uint32_t bg, int scale);
