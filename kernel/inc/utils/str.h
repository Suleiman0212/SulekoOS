#pragma once

#include <stdarg.h>
#include <stdint.h>

void utoa(uint64_t value, char *buffer, int base);
void itoa(int64_t value, char *buffer, int base);
void print(const char *fmt, ...);
