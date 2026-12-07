#include "idt.h"

#define IDT_ENTRIES 256

struct idt_entry {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t zero;
  uint8_t flags;
  uint16_t offset_high;
} __attribute__((packed));

struct idt_ptr {
  uint16_t limit;
  uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[IDT_ENTRIES];
static struct idt_ptr idtr;

extern void idt_load(uint32_t idtr_address);
extern void keyboard_interrupt_stub(void);

void idt_set_gate(uint8_t vector, uint32_t handler, uint16_t selector, uint8_t flags) {

  idt[vector].offset_low = handler & 0xFFFF;
  idt[vector].selector = selector;
  idt[vector].zero = 0;
  idt[vector].flags = flags;
  idt[vector].offset_high = (handler >> 16) & 0xFFFF;
}

void idt_init(void) {

  for (int i = 0; i < IDT_ENTRIES; i++) {
    idt_set_gate(i, 0, 0, 0);
  }

  // IRQ1: Keyboard
  idt_set_gate(33, (uint32_t)keyboard_interrupt_stub, 0x08, 0x8E);

  idtr.limit = sizeof(idt) - 1;
  idtr.base = (uint32_t)&idt;

  idt_load((uint32_t)&idtr);
}