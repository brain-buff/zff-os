#ifndef ARCH_X86_IO_H
#define ARCH_X86_IO_H

#include <stdint.h>

static inline void outb(uint16_t port, uint8_t val) {
  __asm__ volatile("outb %0, %1" ::"a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
  uint8_t v;
  __asm__ volatile("inb %1, %0" : "=a"(v) : "Nd"(port));
  return v;
}

static inline unsigned int irq_save(void) {
  unsigned int flags;
  __asm__ volatile("pushf; pop %0; cli" : "=r"(flags)::"memory");
  return flags;
}

static inline void irq_restore(unsigned int flags) {
  __asm__ volatile("push %0; popf" ::"r"(flags) : "memory", "cc");
}

static inline void irq_disable(void) { __asm__ volatile("cli" ::: "memory"); }
static inline void irq_enable(void) { __asm__ volatile("sti" ::: "memory"); }

#endif
