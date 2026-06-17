#include "gfx/fb.h"

uint32_t *fb_buffer;
uint32_t fb_width;
uint32_t fb_height;
uint32_t fb_pitch;
FramebufferFormat fb_format;

void fb_init() {
  fb_buffer = boot_info->framebuffer.buffer;
  fb_width = boot_info->framebuffer.width;
  fb_height = boot_info->framebuffer.height;
  fb_pitch = boot_info->framebuffer.pitch;
  fb_format = boot_info->framebuffer.format;
}

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t rgb) {
  uint32_t color;
  if (boot_info->framebuffer.format == FB_FORMAT_RGB) {
    color =
        ((rgb & 0x0000FF) << 16) | (rgb & 0x00FF00) | ((rgb & 0xFF0000) >> 16);
  } else {
    color = rgb;
  }
  fb_buffer[y * fb_pitch + x] = color;
}

void fb_safe_put_pixel(int32_t x, int32_t y, uint32_t color) {
  if (x < 0 || y < 0)
    return;

  if ((uint32_t)x >= fb_width || (uint32_t)y >= fb_height)
    return;
  fb_put_pixel((uint32_t)x, (uint32_t)y, color);
}
