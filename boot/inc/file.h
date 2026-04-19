#pragma once

#include "efi.h"

typedef struct {
  UINT8 *buffer;
  UINTN size;
} File;

File file_load(EFI_HANDLE image, CHAR16 *path);
