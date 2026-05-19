#pragma once

#include "gfx/psf.h"
#include <stdint.h>

typedef struct {
  char ch;
  uint32_t fg;
  uint32_t bg;
} TermCell;

// extern int term_scale;
// extern int term_rows;
// extern int term_cols;
// extern int term_cur_row;
// extern int term_cur_col;
// extern uint32_t term_cur_fg;
// extern uint32_t term_cur_bg;

void term_init(PSF_Font *font, unsigned char *font_file, int scale);
void term_clear();
void term_printchar(char ch);
void term_print(const char *str);
void term_set_bg(uint32_t rgb);
void term_set_fg(uint32_t rgb);
