#pragma once

#include <stddef.h>

#define HEAP_START_PAGES 64

void heap_init();
void *heap_alloc(size_t size);
