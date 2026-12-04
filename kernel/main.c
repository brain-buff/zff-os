#include "../arch/x86/idt.h"
#include "../arch/x86/io.h"
#include "../arch/x86/pic.h"
#include "../drivers/video/vga.h"

void kernel_main(void) {
  clear();

  idt_init();
  pic_remap();

  uint8_t mask = inb(0x21);
  outb(0x21, mask & ~2);

  __asm__ volatile("sti");

  for (;;)
    __asm__ volatile("hlt");
}
