#include "boot_info.h"
#include "cyr_a8x16.h"
#include "gfx/fb.h"
#include "gfx/psf.h"
#include "gfx/term.h"
#include "mem/heap.h"
#include "mem/pmm.h"
#include "utils/str.h"

BootInfo *boot_info;

void _start(BootInfo *info) {
  if (info->magic != BOOT_INFO_MAGIC)
    for (;;)
      ;
  boot_info = info;

  pmm_init();  // Physical Memory Maneger
  heap_init(); // HEAP
  fb_init();   // Framebuffer
  fb_fill_screen(FB_COLOR_BLACK);

  // Terminal
  PSF_Font *font = psf_load(cyr_a8x16_psfu);
  term_init(font, cyr_a8x16_psfu, 1);
  print("SULEKO.\n");

// Debug
#ifdef DEBUG
  print("Kernel base: %x\n", boot_info->kernel_base);
  print("Kernel size: %ukb\n", boot_info->kernel_size / 1024);
  print("Memmap entries: %u(%ukb)\n", boot_info->memory_map_entries_count,
        boot_info->memory_map_entries_count * sizeof(MemoryMapEntry));
  uint64_t pages = pmm_frames_count();
  print("Total Pages: %u(%umb)\n", pages, pages * PMM_PAGE_SIZE / 1024 / 1024);

  uint64_t free_pages = pmm_free_frames_count();
  print("Free pages: %u(%umb)\n", free_pages,
        free_pages * PMM_PAGE_SIZE / 1024 / 1024);
#endif /* ifdef DEBUF */

  for (;;)
    ;
}
