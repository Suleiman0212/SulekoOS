#include "app/term.h"
#include "gfx/fb.h"
#include "gfx/psf.h"
#include "mem/mem.h"

#define TERM_TAB_SIZE 4

PSF_Font *term_psf_font;
unsigned char *term_psf_font_file;
int term_scale = 1;
int term_rows = 0;
int term_cols = 0;
int term_cur_row = 0;
int term_cur_col = 0;
uint32_t term_cur_fg = FB_COLOR_WHITE;
uint32_t term_cur_bg = FB_COLOR_BLACK;

TermCell *term_buffer;
#define TERM_CELL(x, y) term_buffer[(y) * term_cols + x]

void term_init(PSF_Font *font, unsigned char *font_file, int scale) {
  term_psf_font = font;
  term_psf_font_file = font_file;
  term_scale = scale;
  term_cols = fb_width / (font->width * scale);
  term_rows = fb_height / (font->height * scale);
  term_buffer = (TermCell *)mem_alloc(term_rows * term_cols * sizeof(TermCell));
  term_clear();
}

void term_render() {
  for (int y = 0; y < term_rows; y++) {
    for (int x = 0; x < term_cols; x++) {
      TermCell cell = TERM_CELL(x, y);
      psf_render_char(term_psf_font, term_psf_font_file, cell.ch, x, y, cell.fg,
                      cell.bg, term_scale);
    }
  }
}

void term_clear() {
  term_cur_col = 0;
  term_cur_row = 0;

  for (int y = 0; y < term_rows; y++) {
    for (int x = 0; x < term_cols; x++) {
      TERM_CELL(x, y).ch = ' ';
      TERM_CELL(x, y).fg = term_cur_fg;
      TERM_CELL(x, y).bg = term_cur_bg;
    }
  }

  fb_fill_screen(term_cur_bg);
}

void term_scroll() {
  for (int y = 1; y < term_rows; y++) {
    for (int x = 0; x < term_cols; x++) {
      TERM_CELL(x, y - 1) = TERM_CELL(x, y);
    }
  }

  for (int x = 0; x < term_cols; x++) {
    TERM_CELL(x, term_rows - 1).ch = ' ';
    TERM_CELL(x, term_rows - 1).fg = term_cur_fg;
    TERM_CELL(x, term_rows - 1).bg = term_cur_bg;
  }

  term_cur_row = term_rows - 1;
}

void term_put_at(char ch, int x, int y, uint32_t fg, uint32_t bg) {
  TERM_CELL(x, y).ch = ch;
  TERM_CELL(x, y).fg = fg;
  TERM_CELL(x, y).bg = bg;

  psf_render_char(term_psf_font, term_psf_font_file, ch, x, y, fg, bg,
                  term_scale);
}

void term_printchar(char ch) {
  switch (ch) {
  case '\n':
    term_cur_col = 0;
    term_cur_row++;

    if (term_cur_row >= term_rows) {
      term_scroll();
      term_render();
    }
    return;

  case '\r':
    term_cur_col = 0;
    return;

  case '\t': {
    int spaces = TERM_TAB_SIZE - (term_cur_col % TERM_TAB_SIZE);

    for (int i = 0; i < spaces; i++) {
      term_printchar(' ');
    }
    return;
  }

  case '\b':
    if (term_cur_col > 0) {
      term_cur_col--;
    } else if (term_cur_row > 0) {
      term_cur_row--;
      term_cur_col = term_cols - 1;
    } else {
      return;
    }

    term_put_at(' ', term_cur_col, term_cur_row, term_cur_fg, term_cur_bg);
    return;

  default:
    term_put_at(ch, term_cur_col, term_cur_row, term_cur_fg, term_cur_bg);
    break;
  }

  term_cur_col++;
  if (term_cur_col >= term_cols) {
    term_cur_col = 0;
    term_cur_row++;

    if (term_cur_row >= term_rows) {
      term_scroll();
      term_render();
    }
  }
}

void term_print(const char *str) {
  while (*str) {
    term_printchar(*str++);
  }
}

void term_set_bg(uint32_t rgb) { term_cur_bg = rgb; }

void term_set_fg(uint32_t rgb) { term_cur_fg = rgb; }
