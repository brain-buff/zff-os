#include "keyboard.h"
#include "../../arch/x86/io.h"
#include "../../kernel/events/event.h"


void handle_key(unsigned char scancode) {
  static unsigned char modif = 0;
  unsigned char is_released = (scancode & 0x80) ? 1 : 0;
  unsigned char rkey = scancode & 0x7F;

  keyboard_event_t k_e = {.code = rkey, .modif = modif, .pressed = is_released};
  event_t e_t = {.data = k_e, .type =  EVENT_KEYBOARD};
  
  event_emit(&e_t);
}

void kbd_handler_c(void) {
  uint8_t sc = inb(0x60);
  handle_key(sc);
  outb(0x20, 0x20);
}
