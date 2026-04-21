#include "boot_info.h"
#include "fb/fb.h"
#include "mem/heap.h"
#include "mem/pmm.h"

BootInfo *boot_info;

void _start(BootInfo *info) {
  if (info->magic != BOOT_INFO_MAGIC)
    for (;;)
      ;
  boot_info = info;

  fb_init();
  fb_fill_screen(FB_COLOR_WHITE);
  pmm_init();
  heap_init();
  fb_draw_rect(100, 100, 100, 100, 0xFFFF0000); // BGRA red
  for (;;)
    ;
}
