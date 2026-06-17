#pragma once

#include "boot_info.h"

#define FB_COLOR_BLACK 0xFF000000
#define FB_COLOR_WHITE 0xFFFFFFFF
#define FB_COLOR_RED 0xFFFF0000

extern BootInfo *boot_info;
extern uint32_t fb_width;
extern uint32_t fb_height;

void fb_init();
void fb_put_pixel(uint32_t x, uint32_t y, uint32_t rgb);
void fb_safe_put_pixel(int32_t x, int32_t y, uint32_t color);

static inline void fb_draw_rect(uint32_t x, uint32_t y, uint32_t width,
                                uint32_t height, uint32_t rgb) {
  for (int i = y; i < y + height; i++)
    for (int j = x; j < x + width; j++)
      fb_put_pixel(j, i, rgb);
}

static inline void fb_fill_screen(uint32_t rgb) {
  fb_draw_rect(0, 0, fb_width, fb_height, rgb);
}
