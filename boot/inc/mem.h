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
  case 3: // EfiBootServicesCode
  case 4: // EfiBootServicesData
  case 7: // EfiConventionalMemory
    return MEMORY_FREE;
  case 1: // EfiLoaderCode
  case 2: // EfiLoaderData
    return MEMORY_BOOTLOADER;
  case 9:  // EfiACPIReclaimMemory
  case 10: // EfiACPIMemoryNVS
    return MEMORY_ACPI;
  case 11: // EfiMemoryMappedIO
  case 12: // EfiMemoryMappedIOPortSpace
    return MEMORY_MMIO;
  default:
    return MEMORY_RESERVED;
  }
}

typedef struct {
  MemoryMapEntry *entries;
  UINTN entries_count;
  UINTN key;
} MemoryMap;

MemoryMap get_memory_map(EFI_HANDLE image);
