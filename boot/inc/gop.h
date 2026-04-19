#pragma once

#include <efi.h>

typedef struct {
  UINT32 *framebuffer;
  UINTN width;
  UINTN height;
  UINTN pitch;
} GOPInfo;

GOPInfo gop_get();
