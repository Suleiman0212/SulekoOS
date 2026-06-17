#pragma once

#include <stdint.h>

typedef struct __attribute__((packed)) {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t ist;
  uint8_t type_attr;
  uint16_t offset_mid;
  uint32_t offset_high;
  uint32_t zero;
} IDTEntry;

typedef struct __attribute__((packed)) {
  uint16_t limit;
  uint64_t base;
} IDTR;

typedef struct __attribute__((packed)) {
  uintptr_t ip;
  uintptr_t cs;
  uintptr_t flags;
  uintptr_t sp;
  uintptr_t ss;
} InterruptFrame;

#define ISR_PTR(name) (void (*)()) isr_##name
#define IRQ_PTR(name) (void (*)()) irq_##name

#define ISR_NOERR(name)                                                        \
  __attribute__((interrupt)) void isr_##name(__attribute__((unused))           \
                                             InterruptFrame *frame)

#define ISR_ERR(name)                                                          \
  __attribute__((interrupt)) void isr_##name(                                  \
      __attribute__((unused)) InterruptFrame *frame, uint64_t error)

#define IRQ(n)                                                                 \
  __attribute__((interrupt)) void irq_##n(__attribute__((unused))              \
                                          InterruptFrame *frame) {             \
    if (irq_handlers[n])                                                       \
      irq_handlers[n](frame);                                                  \
    PIC_SEND_EOI(n);                                                           \
  }

typedef void (*irq_handler_t)(InterruptFrame *);

void idt_init();
void idt_register_irq(int irq, irq_handler_t handler);
