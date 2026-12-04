#include "../arch/x86/idt.h"
#include "../arch/x86/io.h"
#include "../arch/x86/pic.h"
#include "../drivers/video/vga.h"
#include "../drivers/tty/tty.c"
#include "events/event.h"
#include "events/event_queue.h"

void kernel_main(void) {
  clear();

  idt_init();
  pic_remap();

  uint8_t mask = inb(0x21);
  outb(0x21, mask & ~2);

  event_bus_init();
  event_queue_init();
  tty_init();

  __asm__ volatile("sti");

  for (;;) {
    event_t ev;
    while (event_queue_pop(&ev) == 0) {
      event_dispatch(&ev);
    }
    __asm__ volatile("hlt");
  }
}
