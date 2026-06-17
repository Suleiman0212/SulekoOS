#include "cpu/pic.h"

#include "cpu/io.h"

void pic_unmask_irq(unsigned char irq) {
  unsigned char port;
  unsigned char value;

  if (irq < 8) {
    port = PIC1_DATA;
  } else {
    port = PIC2_DATA;
    irq -= 8;
  }

  value = inb(port);
  value &= ~(1 << irq);
  outb(port, value);
}

void pic_init() {
  asm volatile("cli");
  outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
  outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
  outb(0x80, 0);

  outb(PIC1_DATA, PIC_OFFSET_1);
  outb(PIC2_DATA, PIC_OFFSET_2);
  outb(0x80, 0);

  outb(PIC1_DATA, 0x04);
  outb(PIC2_DATA, 0x02);
  outb(0x80, 0);

  outb(PIC1_DATA, ICW4_8086);
  outb(PIC2_DATA, ICW4_8086);
  outb(0x80, 0);

  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);

  asm volatile("sti");
}
