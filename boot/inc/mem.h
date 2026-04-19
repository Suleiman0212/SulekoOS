#pragma once

#include "boot_info.h"
#include "efi.h"

#define MEMORY_FREE 1
#define MEMORY_RESERVED 2
#define MEMORY_ACPI 3
#define MEMORY_MMIO 4
#define MEMORY_BOOTLOADER 5
#define MEMORY_KERNEL 6

static inline uint32_t mem_type(uint32_t type) {
  switch (type) {
  case 7:
    return MEMORY_FREE;
  case 9:
    return MEMORY_ACPI;
  case 10:
    return MEMORY_ACPI;
  case 11:
    return MEMORY_MMIO;
  case 1:
    return MEMORY_BOOTLOADER;
  case 2:
    return MEMORY_BOOTLOADER;
  default:
    return MEMORY_RESERVED;
  }
}

typedef struct {
  MemoryMapEntry *entries;
  UINTN size;
  UINTN key;
} MemoryMap;

MemoryMap get_memory_map(EFI_HANDLE image);
