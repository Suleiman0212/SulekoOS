#include "boot_info.h"
#include "elf.h"
#include "file.h"
#include "gop.h"
#include "mem.h"
#include "utils.h"
#include <efi.h>

#define KERNEL_PATH L"kernel.elf"

EFI_SYSTEM_TABLE *gST;
EFI_BOOT_SERVICES *gBS;

EFI_STATUS EFIAPI efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system) {
  gST = system;
  gBS = system->BootServices;

  gST->ConOut->SetAttribute(gST->ConOut, EFI_WHITE);
  gST->ConOut->ClearScreen(gST->ConOut);
  printn(L"SULEKO BOOT");

  GOPInfo gop = gop_get();
  if (gop.framebuffer == NULL) {
    for (;;)
      ;
  }

  File kernel = file_load(image, KERNEL_PATH);
  if (kernel.buffer == NULL) {
    for (;;)
      ;
  }

  ElfEntry entry = elf_load(kernel);
  if (entry.ptr == NULL) {
    for (;;)
      ;
  }

  MemoryMap mem_map = get_memory_map(image);
  if (mem_map.entries == NULL) {
    for (;;)
      ;
  }

  BootInfo *boot_info = NULL;
  EFI_STATUS status =
      gBS->AllocatePool(EfiLoaderData, sizeof(BootInfo), (void **)&boot_info);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to allocat buffer");
    end_error();
    for (;;)
      ;
  }

  EFI_PHYSICAL_ADDRESS stack = 0;
  status = gBS->AllocatePages(AllocateAnyPages, EfiLoaderData, 4, &stack);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to allocat buffer");
    end_error();
    for (;;)
      ;
  }
  uint8_t *stack_top = (uint8_t *)(stack + 0x4000);

  print(L"Reading memory map...");
  mem_map = get_memory_map(image);
  if (mem_map.entries == NULL) {
    for (;;)
      ;
  }
  print_done();

  boot_info->magic = BOOT_INFO_MAGIC;
  FramebufferFormat fmt = (FramebufferFormat)gop.fmt;
  boot_info->framebuffer =
      (FramebufferInfo){gop.framebuffer, gop.width, gop.height, gop.pitch, fmt};
  boot_info->memory_map = mem_map.entries;
  boot_info->memory_map_size = mem_map.size;
  boot_info->kernel_base = entry.base;
  boot_info->kernel_size = entry.size;

  print(L"Exitin boot services and jumping to kernel...");
  status = gBS->ExitBootServices(image, mem_map.key);
  if (EFI_ERROR(status)) {
    mem_map = get_memory_map(image);
    boot_info->memory_map = mem_map.entries;
    boot_info->memory_map_size = mem_map.size;
    status = gBS->ExitBootServices(image, mem_map.key);
    if (EFI_ERROR(status)) {
      for (;;)
        ;
    }
  }
  __asm__ __volatile__("cli\n"
                       "mov %0, %%rsp\n"
                       "mov %2, %%rdi\n"
                       "jmp *%1\n"
                       :
                       : "r"(stack_top), "r"(entry.ptr), "r"(boot_info)
                       : "rdi");

  for (;;)
    ;
}
