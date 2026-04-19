cmake_minimum_required(VERSION 3.20)
project(SulekoKernel C)

set(CMAKE_C_COMPILER gcc)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(KERNEL_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c)
set(KERNEL_OBJ ${CMAKE_BINARY_DIR}/main.o)
set(KERNEL_ELF ${CMAKE_BINARY_DIR}/kernel.elf)

add_library(kernel_index OBJECT EXCLUDE_FROM_ALL ${KERNEL_SOURCES})
target_include_directories(kernel_index PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)
target_compile_options(kernel_index PRIVATE
    -ffreestanding -mno-red-zone -fno-pie
    -fno-unwind-tables -fno-asynchronous-unwind-tables
    -m64 -mcmodel=large
)

add_custom_command(
    OUTPUT ${KERNEL_OBJ}
    COMMAND gcc -c ${KERNEL_SOURCES}
            -o ${KERNEL_OBJ}
            -I${CMAKE_CURRENT_SOURCE_DIR}/inc
            -I${CMAKE_CURRENT_SOURCE_DIR}/../shared
            -fno-pie -no-pie -ffreestanding -mno-red-zone
            -nostdlib -fno-unwind-tables -fno-asynchronous-unwind-tables
            -fno-exceptions -m64 -mcmodel=large
    DEPENDS ${KERNEL_SOURCES}
)

add_custom_command(
    OUTPUT ${KERNEL_ELF}
    COMMAND ld -o ${KERNEL_ELF} ${KERNEL_OBJ}
            -T${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
            -nostdlib
    DEPENDS ${KERNEL_OBJ}
)

add_custom_target(kernel ALL DEPENDS ${KERNEL_ELF})
