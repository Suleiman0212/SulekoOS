#pragma once

#include "stdint.h"

#define PIT_FRIQUENCY 1000 // 1 tick per 1 ms

void pit_init();
void pit_cpu_sleep(uint64_t ms);
