#pragma once

#include <stdint.h>

typedef struct __attribute__((packed)) {
  uint16_t limit_low;
  uint16_t base_low;
  uint8_t base_mid;
  uint8_t access;
  uint8_t granularity;
  uint8_t base_high;
} GDTEntry;

typedef struct __attribute__((packed)) {
  uint16_t limit;
  uint64_t base;
} GDTR;

void gdt_init();
