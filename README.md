# Suleko OS

A hobby x86_64 operating system with a UEFI bootloader written in C.

## Dependencies

### Arch Linux
```bash
sudo pacman -S gcc mingw-w64-gcc qemu edk2-ovmf xorriso mtools cmake
```

### Ubuntu/Debian
```bash
sudo apt install gcc gcc-mingw-w64-x86-64 qemu-system-x86 \
                 ovmf xorriso mtools cmake
```

## Building

```bash
make              # build and run
make clean        # clean all build artifacts
make run          # run without rebuilding
make usb          # flash to USB drive
```

## Structure

- `boot/`   — UEFI bootloader (mingw-w64, outputs PE/COFF EFI binary)
- `kernel/` — kernel (gcc, outputs ELF binary)
- `ovmf/`   — local OVMF firmware files for QEMU
