#pragma once

#include "mem/heap.h"
#include <stddef.h>
#include <stdint.h>

static inline void mem_cpy(uint8_t *src, uint8_t *dst, size_t size) {
  for (int i = 0; i < size; i++) {
    dst[i] = src[i];
  }
}

static inline void mem_set(uint8_t *dst, uint8_t value, size_t size) {
  for (int i = 0; i < size; i++) {
    dst[i] = value;
  }
}

static void *mem_alloc(size_t size) { return heap_alloc(size); }

static void *mem_calloc(size_t size) {
  void *ptr = heap_alloc(size);
  if (ptr)
    mem_set(ptr, 0, size);
  return ptr;
}
