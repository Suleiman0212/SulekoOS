#include "elf.h"
#include "utils.h"

ElfEntry elf_load(File elf) {
  print(L"Parsing elf...");
  Elf64_Ehdr *ehdr = (Elf64_Ehdr *)elf.buffer;
  if (ehdr->e_ident[0] != 0x7F || ehdr->e_ident[1] != 'E' ||
      ehdr->e_ident[2] != 'L' || ehdr->e_ident[3] != 'F') {
    start_error();
    print(L"bad ELF magic");
    end_error();
    return (ElfEntry){NULL};
  }
  if (ehdr->e_ident[4] != 2 || ehdr->e_machine != 0x3E) {
    start_error();
    print(L"unsupported ELF format");
    end_error();
    return (ElfEntry){NULL};
  }

  Elf64_Phdr *phdrs = (Elf64_Phdr *)((uint8_t *)elf.buffer + ehdr->e_phoff);

  uint64_t min_addr = (uint64_t)-1, max_addr = 0;
  for (int i = 0; i < ehdr->e_phnum; i++) {
    Elf64_Phdr *ph = &phdrs[i];
    if (ph->p_type != 1)
      continue;

    if (ph->p_vaddr < min_addr)
      min_addr = ph->p_vaddr;
    if (ph->p_vaddr + ph->p_memsz > max_addr)
      max_addr = ph->p_vaddr + ph->p_memsz;
  }

  UINTN pages = (max_addr - min_addr + 0xFFF) / 0x1000;
  EFI_PHYSICAL_ADDRESS base = min_addr;

  EFI_STATUS status =
      gBS->AllocatePages(AllocateAddress, EfiLoaderData, pages, &base);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to allocate memory");
    end_error();
    return (ElfEntry){NULL};
  }

  for (int i = 0; i < ehdr->e_phnum; i++) {
    Elf64_Phdr *ph = &phdrs[i];
    if (ph->p_type != 1)
      continue;

    uint8_t *src = (uint8_t *)elf.buffer + ph->p_offset;
    uint8_t *dst = (uint8_t *)(uintptr_t)ph->p_vaddr;
    memcpy(dst, src, ph->p_filesz);
    memset(dst + ph->p_filesz, ph->p_memsz - ph->p_filesz, 0);
  }

  print_done();
  return (ElfEntry){(void (*)())(uintptr_t)ehdr->e_entry, min_addr,
                    max_addr - min_addr};
}
