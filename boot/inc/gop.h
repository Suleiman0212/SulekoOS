#pragma once

#include <efi.h>

typedef enum {
  GOP_FORMAT_RGB = 0,
  GOP_FORMAT_BGR = 1,
} GopFormat;

typedef struct {
  UINT32 *framebuffer;
  UINTN width;
  UINTN height;
  UINTN pitch;
  GopFormat fmt;
} GOPInfo;

GOPInfo gop_get();
