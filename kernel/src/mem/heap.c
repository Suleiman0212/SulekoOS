#include "mem/heap.h"
#include "mem/pmm.h"

uint64_t heap_base;
uint64_t heap_current;
uint64_t heap_size;

void heap_init() {
  heap_base = pmm_alloc_frames(HEAP_START_PAGES);
  heap_current = heap_base;
  heap_size = HEAP_START_PAGES * PMM_PAGE_SIZE;
}

void *heap_alloc(size_t size) {
  size = (size + 7) & ~7ULL;

  if (heap_current + size > heap_base + heap_size)
    return NULL;

  void *ptr = (void *)heap_current;
  heap_current += size;
  return ptr;
}
