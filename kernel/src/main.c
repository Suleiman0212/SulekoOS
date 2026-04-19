#include "boot_info.h"

void draw_rect(uint32_t *fb, uint32_t x, uint32_t y, uint32_t width,
               uint32_t height, uint32_t pitch, uint32_t color) {
  for (uint32_t yy = 0; yy < height; yy++) {
    for (uint32_t xx = 0; xx < width; xx++) {
      fb[(y + yy) * pitch + (x + xx)] = color;
    }
  }
}

void _start(BootInfo *info) {
  if (info->magic != BOOT_INFO_MAGIC)
    for (;;)
      ;

  uint32_t *fb = info->framebuffer.buffer;
  uint32_t pitch = info->framebuffer.pitch / 4;

  draw_rect(fb, 0, 0, info->framebuffer.width, info->framebuffer.height, pitch,
            0x00000000);
  draw_rect(fb, 100, 100, 300, 200, pitch, 0x00FF0000);
  draw_rect(fb, 500, 200, 150, 150, pitch, 0x0000FF00);
  draw_rect(fb, 800, 300, 100, 400, pitch, 0x000000FF);

  for (;;)
    ;
}
