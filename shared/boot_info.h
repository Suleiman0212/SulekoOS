#pragma once

#include <stdint.h>

#define BOOT_INFO_MAGIC 0x53554C454B4F

#define MEMORY_FREE 1
#define MEMORY_RESERVED 2
#define MEMORY_ACPI 3
#define MEMORY_MMIO 4
#define MEMORY_BOOTLOADER 5
#define MEMORY_KERNEL 6

typedef struct {
  uint64_t base;
  uint64_t size;
  uint32_t type;
  uint32_t _pad;
} MemoryMapEntry;

typedef enum {
  FB_FORMAT_RGB = 0,
  FB_FORMAT_BGR = 1,
} FramebufferFormat;

typedef struct {
  uint32_t *buffer;
  uint32_t width;
  uint32_t height;
  uint32_t pitch;
  FramebufferFormat format;
} FramebufferInfo;

typedef struct {
  uint64_t magic;
  FramebufferInfo framebuffer;
  MemoryMapEntry *memory_map;
  uint64_t memory_map_entries_count;
  uint64_t kernel_base;
  uint64_t kernel_size;
} BootInfo;
