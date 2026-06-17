#include "drv/pit.h"
#include "cpu/idt.h"
#include "cpu/io.h"
#include "cpu/pic.h"

uint64_t ticks_left = 0;

void pit_handler(InterruptFrame *frame) {
  if (ticks_left > 0) {
    ticks_left -= 1;
  }
}

void pit_cpu_sleep(uint64_t ms) {
  ticks_left = ms;
  while (ticks_left > 0) {
    asm("hlt");
  }
}

void pit_init() {
  idt_register_irq(0, pit_handler);
  pic_unmask_irq(0);

  uint32_t divisor = 1193180 / PIT_FRIQUENCY;
  outb(0x43, 0x36);
  outb(0x40, (uint8_t)(divisor & 0xFF));
  outb(0x40, (uint8_t)(divisor >> 8) & 0xFF);
}
