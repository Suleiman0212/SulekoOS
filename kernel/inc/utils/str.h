#pragma once

#include "app/term.h"
#include "stddef.h"
#include <stdarg.h>
#include <stdint.h>

int strncmp(const char *s1, const char *s2, size_t n);
void utoa(uint64_t value, char *buffer, int base);
void itoa(int64_t value, char *buffer, int base);
void print(const char *fmt, ...);

static inline void log_ok(const char *msg) {
  term_set_fg(0x888888);
  print("[");
  term_set_fg(0x00ff00);
  print(" OK ");
  term_set_fg(0x888888);
  print("] ");
  term_set_fg(0xffffff);
  print(msg);
  print("\n");
}

static inline void log_info(const char *msg) {
  term_set_fg(0x888888);
  print("[");
  term_set_fg(0x00aaff);
  print("INFO");
  term_set_fg(0x888888);
  print("] ");
  term_set_fg(0xffffff);
  print(msg);
  print("\n");
}

static inline void log_fail(const char *msg) {
  term_set_fg(0x888888);
  print("[");
  term_set_fg(0xff0000);
  print("FAIL");
  term_set_fg(0x888888);
  print("] ");
  term_set_fg(0xffffff);
  print(msg);
  print("\n");
}
