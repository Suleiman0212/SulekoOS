#pragma once

#include "efi.h"

extern EFI_SYSTEM_TABLE *gST;
extern EFI_BOOT_SERVICES *gBS;

static void print(CHAR16 *text) {
  gST->ConOut->OutputString(gST->ConOut, text);
}

static inline void printn(CHAR16 *text) {
  print(text);
  print(L"\n\r");
}

static inline void print_done() {
  print(L" [");
  gST->ConOut->SetAttribute(gST->ConOut, EFI_GREEN);
  print(L"done");
  gST->ConOut->SetAttribute(gST->ConOut, EFI_WHITE);
  printn(L"]");
}

static inline void start_error() {
  print(L" [");
  gST->ConOut->SetAttribute(gST->ConOut, EFI_RED);
}

static inline void end_error() {
  gST->ConOut->SetAttribute(gST->ConOut, EFI_WHITE);
  printn(L"]");
}

static inline void memcpy(uint8_t *dst, uint8_t *src, UINTN size) {
  for (UINTN i = 0; i < size; i++)
    dst[i] = src[i];
}

static inline void memset(uint8_t *dst, UINTN size, uint8_t val) {
  for (UINTN i = 0; i < size; i++)
    dst[i] = val;
}
