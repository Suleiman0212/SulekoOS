#include "app/term.h"
#include "boot_info.h"
#include "cpu/gdt.h"
#include "cpu/idt.h"
#include "cyr_a8x16.h"
#include "drv/pit.h"
#include "drv/ps2kbd.h"
#include "gfx/fb.h"
#include "gfx/psf.h"
#include "mem/heap.h"
#include "mem/pmm.h"
#include "utils/str.h"

BootInfo *boot_info;

void _start(BootInfo *info) {
  if (info->magic != BOOT_INFO_MAGIC)
    for (;;)
      ;
  boot_info = info;

  pmm_init();
  heap_init();
  fb_init();
  fb_fill_screen(FB_COLOR_BLACK);

  PSF_Font *font = psf_load(cyr_a8x16_psfu);
  term_init(font, cyr_a8x16_psfu, 2);

  term_set_fg(0xaa33bb);
  print("SULEKO OS\n\n");
  term_set_fg(0xffffff);

  log_ok("PMM");
  log_ok("Heap");
  log_ok("Framebuffer");
  log_ok("Terminal");

  gdt_init();
  log_ok("GDT");

  idt_init();
  log_ok("IDT");

  pit_init();
  log_ok("PIT");

  kbd_init();
  log_ok("PS2 KBD");

  log_info("All systems initialized");
  for (;;)
    ;
}
