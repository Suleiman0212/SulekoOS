#include "mem/pmm.h"
#include "boot_info.h"

uint64_t *pmm_bitmap;
uint64_t pmm_frames;
uint64_t pmm_base;

void bitmap_set(uint64_t frame) {
  pmm_bitmap[frame / 64] |= (1ULL << (frame % 64));
}

void bitmap_clear(uint64_t frame) {
  pmm_bitmap[frame / 64] &= ~(1ULL << (frame % 64));
}

int bitmap_test(uint64_t frame) {
  return (pmm_bitmap[frame / 64] >> (frame % 64)) & 1;
}

void pmm_init() {
  MemoryMapEntry *best = NULL;

  uint64_t entry_count = boot_info->memory_map_entries_count;

  for (uint64_t i = 0; i < entry_count; i++) {
    MemoryMapEntry *entry = &boot_info->memory_map[i];
    if (entry->type == MEMORY_FREE) {
      if (!best || entry->size > best->size)
        best = entry;
    }
  }

  uint64_t mem_top = 0;
  for (uint64_t i = 0; i < entry_count; i++) {
    MemoryMapEntry *entry = &boot_info->memory_map[i];
    if (entry->type == MEMORY_FREE) {
      uint64_t end = entry->base + entry->size;
      if (end > mem_top)
        mem_top = end;
    }
  }
  pmm_frames = mem_top / PMM_PAGE_SIZE;
  pmm_base = 0;

  uint64_t bitmap_bytes = (pmm_frames + 63) / 64 * 8;
  pmm_bitmap = (uint64_t *)best->base;

  for (uint64_t i = 0; i < pmm_frames / 64 + 1; i++) {
    pmm_bitmap[i] = ~0ULL;
  }

  for (uint64_t i = 0; i < entry_count; i++) {
    MemoryMapEntry *entry = &boot_info->memory_map[i];

    if (entry->type != MEMORY_FREE)
      continue;

    uint64_t start_frame = (entry->base + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
    uint64_t end_frame = (entry->base + entry->size) / PMM_PAGE_SIZE;
    for (uint64_t f = start_frame; f < end_frame; f++)
      bitmap_clear(f);
  }

  uint64_t bm_start = best->base / PMM_PAGE_SIZE;
  uint64_t bm_end =
      (best->base + bitmap_bytes + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
  for (uint64_t f = bm_start; f < bm_end; f++)
    bitmap_set(f);

  uint64_t kstart = boot_info->kernel_base / PMM_PAGE_SIZE;
  uint64_t kend =
      (boot_info->kernel_base + boot_info->kernel_size + PMM_PAGE_SIZE - 1) /
      PMM_PAGE_SIZE;
  for (uint64_t f = kstart; f < kend; f++)
    bitmap_set(f);
}

uint64_t pmm_alloc_frames(uint64_t n) {
  uint64_t count = 0;
  uint64_t start = 0;
  for (uint64_t i = 0; i < pmm_frames; i++) {
    if (!bitmap_test(i)) {
      if (count == 0)
        start = i;
      count++;

      if (count == n) {
        for (uint64_t j = start; j < start + n; j++)
          bitmap_set(j);
        return pmm_base + start * PMM_PAGE_SIZE;
      }
    } else {
      count = 0;
    }
  }

  return 0;
}

uint64_t pmm_alloc_frame(void) { return pmm_alloc_frames(1); }

void pmm_free_frame(uint64_t addr) {
  uint64_t frame = (addr - pmm_base) / PMM_PAGE_SIZE;
  bitmap_clear(frame);
}

uint64_t pmm_frames_count() { return pmm_frames; }

uint64_t pmm_free_frames_count() {
  uint64_t count = 0;
  for (int i = 0; i < pmm_frames; i++)
    if (!bitmap_test(i))
      count++;

  return count;
}
