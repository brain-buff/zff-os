#include "arch/x86/idt.h"

extern void idt_load(struct idt_ptr *);
extern void isr_kbd(void);
extern void isr_default(void);

static struct idt_entry idt[256];
static struct idt_ptr idtp;

static void idt_set_gate(int n, uint32_t handler, uint8_t type_attr) {
    idt[n].offset_low  = handler & 0xFFFF;
    idt[n].selector    = 0x08;
    idt[n].zero        = 0;
    idt[n].type_attr   = type_attr;
    idt[n].offset_high = (handler >> 16) & 0xFFFF;
}

void idt_init(void) {
    idtp.limit = sizeof(idt) - 1;
    idtp.base  = (uint32_t)&idt;

    for (int i = 0; i < 256; i++)
        idt_set_gate(i, (uint32_t)isr_default, 0x8E);

    idt_set_gate(0x21, (uint32_t)isr_kbd, 0x8E);

    idt_load(&idtp);
}
