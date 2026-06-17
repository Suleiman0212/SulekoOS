#include "utils/str.h"
#include "app/term.h"

int strncmp(const char *s1, const char *s2, size_t n) {
  while (n && *s1 && (*s1 == *s2)) {
    ++s1;
    ++s2;
    --n;
  }
  if (n == 0) {
    return 0;
  } else {
    return (*(unsigned char *)s1 - *(unsigned char *)s2);
  }
}

void utoa(uint64_t value, char *buffer, int base) {
  char temp[32];
  int i = 0;

  if (value == 0) {
    buffer[0] = '0';
    buffer[1] = 0;
    return;
  }

  while (value > 0) {
    int digit = value % base;

    if (digit < 10)
      temp[i++] = '0' + digit;
    else
      temp[i++] = 'A' + (digit - 10);

    value /= base;
  }

  int j = 0;
  while (i > 0) {
    buffer[j++] = temp[--i];
  }

  buffer[j] = 0;
}

void itoa(int64_t value, char *buffer, int base) {
  if (value < 0) {
    *buffer++ = '-';
    uint64_t u = (uint64_t)(-(value + 1)) + 1;
  } else {
    utoa((uint64_t)value, buffer, base);
  }
}

void print(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);

  char buffer[65];
  while (*fmt) {
    if (*fmt != '%') {
      term_printchar(*fmt++);
      continue;
    }

    fmt++;

    switch (*fmt) {
    case 'd': {
      int value = va_arg(args, int);
      itoa(value, buffer, 10);
      term_print(buffer);
      break;
    }

    case 'u': {
      uint64_t value = va_arg(args, uint64_t);
      utoa(value, buffer, 10);
      term_print(buffer);
      break;
    }

    case 'x': {
      uint64_t value = va_arg(args, uint64_t);
      utoa(value, buffer, 16);
      term_print("0x");
      term_print(buffer);
      break;
    }

    case 'p': {
      uint64_t ptr = (uint64_t)va_arg(args, void *);
      term_print("0x");
      utoa(ptr, buffer, 16);
      term_print(buffer);
      break;
    }

    case 's': {
      char *str = va_arg(args, char *);
      term_print(str ? str : "(null)");
      break;
    }

    case 'c': {
      char ch = (char)va_arg(args, int);
      term_printchar(ch);
      break;
    }

    case '%': {
      term_printchar('%');
      break;
    }
    default:
      term_printchar('%');
      term_printchar(*fmt);
      break;
    }
    fmt++;
  }

  va_end(args);
}
