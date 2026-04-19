cmake_minimum_required(VERSION 3.20)
project(SulekoBoot C)

set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BOOT_SOURCES
    src/main.c
    src/file.c
    src/elf.c
    src/gop.c
    src/mem.c
)

add_executable(BOOTX64.EFI ${BOOT_SOURCES})

target_include_directories(BOOTX64.EFI PRIVATE inc efi-inc ${CMAKE_CURRENT_SOURCE_DIR}/../shared)

target_compile_options(BOOTX64.EFI PRIVATE
    -ffreestanding
    -fno-stack-protector
    -fno-stack-check
    -fshort-wchar
    -mno-red-zone
    -fno-builtin
    -Wall
)

target_link_options(BOOTX64.EFI PRIVATE
    -nostdlib
    -Wl,-dll
    -Wl,--subsystem,10
    -Wl,-e,efi_main
    -Wl,--image-base,0x400000
)

set_target_properties(BOOTX64.EFI PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    PREFIX ""
    SUFFIX ""
)
