cmake_minimum_required(VERSION 3.20)
project(SulekoKernel C)
set(CMAKE_C_COMPILER gcc)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(KERNEL_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/mem/pmm.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/mem/heap.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/fb.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/term.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/str.c
)

set(KERNEL_ELF ${CMAKE_BINARY_DIR}/kernel.elf)

add_library(kernel_index OBJECT EXCLUDE_FROM_ALL ${KERNEL_SOURCES})
target_include_directories(kernel_index PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/assets
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)
target_compile_options(kernel_index PRIVATE
    -ffreestanding -mno-red-zone -fno-pie
    -fno-unwind-tables -fno-asynchronous-unwind-tables
    -m64 -mcmodel=large -DDEBUG
)

set(KERNEL_OBJECTS)
foreach(SRC ${KERNEL_SOURCES})
  get_filename_component(SRC_NAME ${SRC} NAME_WE)
  set(OBJ ${CMAKE_BINARY_DIR}/${SRC_NAME}.o)
  list(APPEND KERNEL_OBJECTS ${OBJ})

  add_custom_command(
        OUTPUT ${OBJ}
        COMMAND gcc -c ${SRC}
                -o ${OBJ}
                -I${CMAKE_CURRENT_SOURCE_DIR}/inc
                -I${CMAKE_CURRENT_SOURCE_DIR}/assets
                -I${CMAKE_CURRENT_SOURCE_DIR}/../shared
                -fno-pie -no-pie -ffreestanding -mno-red-zone
                -nostdlib -fno-unwind-tables -fno-asynchronous-unwind-tables
                -fno-exceptions -m64 -mcmodel=large -DDEBUG
        DEPENDS ${SRC}
    )
endforeach()

add_custom_command(
    OUTPUT ${KERNEL_ELF}
    COMMAND ld -o ${KERNEL_ELF} ${KERNEL_OBJECTS}
            -T${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
            -nostdlib
    DEPENDS ${KERNEL_OBJECTS}
)

add_custom_target(kernel ALL DEPENDS ${KERNEL_ELF})
