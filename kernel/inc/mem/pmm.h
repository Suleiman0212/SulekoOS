#pragma once

#include "boot_info.h"
#include <stddef.h>

extern BootInfo *boot_info;

#define PMM_PAGE_SIZE 0x1000

void pmm_init();
uint64_t pmm_alloc_frame(void);
uint64_t pmm_alloc_frames(uint64_t n);
void pmm_free_frame(uint64_t addr);
uint64_t pmm_frames_count();
uint64_t pmm_free_frames_count();
