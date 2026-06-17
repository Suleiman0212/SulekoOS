#pragma once

#include "cpu/io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1

#define ICW1_INIT 0x10
#define ICW1_ICW4 0x01

#define ICW4_8086 0x01

#define PIC_OFFSET_1 0x20
#define PIC_OFFSET_2 0x28

static inline void pic_master_eoi() { outb(0x20, 0x20); }
static inline void pic_slave_eoi() { outb(0xA0, 0x20); }
#define PIC_SEND_EOI(n)                                                        \
  do {                                                                         \
    if ((n) >= 8) {                                                            \
      pic_slave_eoi();                                                         \
    }                                                                          \
    pic_master_eoi();                                                          \
  } while (0)

void pic_unmask_irq(unsigned char irq);

void pic_init();
