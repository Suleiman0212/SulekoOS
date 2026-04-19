#include "mem.h"
#include "utils.h"

MemoryMap get_memory_map(EFI_HANDLE image) {
  UINTN map_size = 0;
  EFI_MEMORY_DESCRIPTOR *efi_map;
  UINTN map_key;
  UINTN descriptor_size;
  UINT32 descriptor_version;

  EFI_STATUS status = gBS->GetMemoryMap(&map_size, NULL, &map_key,
                                        &descriptor_size, &descriptor_version);

  if (status != EFI_BUFFER_TOO_SMALL) {
    start_error();
    print(L"failed to get memory map size");
    end_error();
    return (MemoryMap){NULL, 0, 0};
  }

  map_size += 4 * descriptor_size;
  status = gBS->AllocatePool(EfiLoaderData, map_size, (VOID **)&efi_map);

  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to allocate memory");
    end_error();
    return (MemoryMap){NULL, 0, 0};
  }

  status = gBS->GetMemoryMap(&map_size, efi_map, &map_key, &descriptor_size,
                             &descriptor_version);

  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to get memory map");
    end_error();
    return (MemoryMap){NULL, 0, 0};
  }

  UINTN efi_count = map_size / descriptor_size;

  MemoryMapEntry *mem_map = (MemoryMapEntry *)efi_map;
  for (UINTN i = 0; i < map_size / descriptor_size; i++) {
    EFI_MEMORY_DESCRIPTOR *d =
        (EFI_MEMORY_DESCRIPTOR *)((uint8_t *)efi_map + i * descriptor_size);
    UINT64 base = d->PhysicalStart;
    UINT64 size = d->NumberOfPages * 0x1000;
    UINT32 type = mem_type(d->Type);
    mem_map[i].base = base;
    mem_map[i].size = size;
    mem_map[i].type = type;
    mem_map[i]._pad = 0;
  }

  return (MemoryMap){mem_map, efi_count, map_key};
}
