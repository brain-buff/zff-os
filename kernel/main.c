#include "../arch/x86/idt.h"
#include "../arch/x86/io.h"
#include "../arch/x86/pic.h"
#include "../drivers/tty/tty.c"
#include "../drivers/video/vga.h"
#include "events/event.h"
#include "events/event_queue.h"
#include "mm/kmalloc.h"
#include "mm/pmm.h"
#include <stddef.h>

#define MAGIC 0x2BADB002

void kernel_main(unsigned int magic, multiboot_info_t *mbi) {
  if (magic != MAGIC) {
    // idfk;
  }
  clear();

  idt_init();
  pic_remap();

  uint8_t mask = inb(0x21);
  outb(0x21, mask & ~2);

  event_bus_init();
  event_queue_init();

  tty_init();

  // memory managers init
  pmm_init(mbi); // set static mbi
  void *m = mem_allocator_init();

  if (m == NULL) {
    // TODO: write logic to check NULL error
  }

  __asm__ volatile("sti");

  for (;;) {
    event_t ev;
    while (event_queue_pop(&ev) == 0) {
      event_dispatch(&ev);
    }
    __asm__ volatile("hlt");
  }
}
