#include "cpu/idt.h"
#include "app/term.h"
#include "cpu/pic.h"
#include "utils/str.h"

ISR_NOERR(divide_error) {
  term_set_fg(0xff0000);
  print("\nKERNEL PANIC: #DE DIVIDE_ERROR\n");
  for (;;)
    ;
}

ISR_ERR(double_fault) {
  term_set_fg(0xff0000);
  print("\nKERNEL PANIC: #DF DOUBLE_FAULT\n");
  for (;;)
    ;
}

ISR_NOERR(syscall) {
  term_set_fg(0xff0000);
  print("\nSYSCALL: %d\n", frame->cs);
}

IDTEntry idt[256];
IDTR idtr;
irq_handler_t irq_handlers[16];

IRQ(0)
IRQ(1)
IRQ(2)
IRQ(3)
IRQ(4)
IRQ(5)
IRQ(6)
IRQ(7)
IRQ(8)
IRQ(9)
IRQ(10)
IRQ(11)
IRQ(12)
IRQ(13)
IRQ(14)
IRQ(15)

void idt_set_entry(int index, int ist, int attr, void (*handler)()) {
  uint64_t addr = (uint64_t)handler;

  idt[index] = (IDTEntry){.offset_low = addr & 0xFFFF,
                          .selector = 0x08,
                          .ist = ist,
                          .type_attr = attr,
                          .offset_mid = (addr >> 16) & 0xFFFF,
                          .offset_high = (addr >> 32),
                          .zero = 0};
}

void irq_init() {
  idt_set_entry(0x20, 0, 0x8E, IRQ_PTR(0));
  idt_set_entry(0x21, 0, 0x8E, IRQ_PTR(1));
  idt_set_entry(0x22, 0, 0x8E, IRQ_PTR(2));
  idt_set_entry(0x23, 0, 0x8E, IRQ_PTR(3));
  idt_set_entry(0x24, 0, 0x8E, IRQ_PTR(4));
  idt_set_entry(0x25, 0, 0x8E, IRQ_PTR(5));
  idt_set_entry(0x26, 0, 0x8E, IRQ_PTR(6));
  idt_set_entry(0x27, 0, 0x8E, IRQ_PTR(7));
  idt_set_entry(0x28, 0, 0x8E, IRQ_PTR(8));
  idt_set_entry(0x29, 0, 0x8E, IRQ_PTR(9));
  idt_set_entry(0x2A, 0, 0x8E, IRQ_PTR(10));
  idt_set_entry(0x2B, 0, 0x8E, IRQ_PTR(11));
  idt_set_entry(0x2C, 0, 0x8E, IRQ_PTR(12));
  idt_set_entry(0x2D, 0, 0x8E, IRQ_PTR(13));
  idt_set_entry(0x2E, 0, 0x8E, IRQ_PTR(14));
  idt_set_entry(0x2F, 0, 0x8E, IRQ_PTR(15));
}

void idt_register_irq(int irq, irq_handler_t handler) {
  irq_handlers[irq] = handler;
}

void idt_init() {
  idt_set_entry(0, 0, 0x8E, ISR_PTR(divide_error));
  idt_set_entry(8, 1, 0x8E, ISR_PTR(double_fault));
  pic_init();
  irq_init();

  idtr.limit = sizeof(idt) - 1;
  idtr.base = (uint64_t)&idt;
  asm volatile("lidt %0" : : "m"(idtr));
  asm volatile("sti");
}
