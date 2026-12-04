#include "keyboard.h"
#include "../../arch/x86/io.h"
#include "../tty/tty.c"

unsigned char to_ascii(unsigned char ch) {
  switch (ch) {
  case 16:
    return 'q';
  case 17:
    return 'w';
  case 18:
    return 'e';
  case 19:
    return 'r';
  case 20:
    return 't';
  case 21:
    return 'y';
  case 22:
    return 'u';
  case 23:
    return 'i';
  case 24:
    return 'o';
  case 25:
    return 'p';

  case 30:
    return 'a';
  case 31:
    return 's';
  case 32:
    return 'd';
  case 33:
    return 'f';
  case 34:
    return 'g';
  case 35:
    return 'h';
  case 36:
    return 'j';
  case 37:
    return 'k';
  case 38:
    return 'l';

  case 44:
    return 'z';
  case 45:
    return 'x';
  case 46:
    return 'c';
  case 47:
    return 'v';
  case 48:
    return 'b';
  case 49:
    return 'n';
  case 50:
    return 'm';

  default:
    return 0;
  }
}

unsigned char w_buff[256];

void handle_default(unsigned char key) { unsigned char a_key = to_ascii(key); }

key_handler_t bit_combo_table[8] = {
    [0] = handle_default,
};

void handle_key(unsigned char scancode) {
  static unsigned char modif = 0;
  unsigned char is_released = (scancode & 0x80) ? 1 : 0;
  unsigned char rkey = scancode & 0x7F;

  switch (rkey) {
  case 29:
    is_released ? (modif &= ~1) : (modif |= 1);
    break;
  case 16 ... 25:
  case 30 ... 38:
  case 44 ... 50:
    if (!is_released) {
      bit_combo_table[modif](rkey);
      break;
    }
  }
}

void kbd_handler_c(void) {
  uint8_t sc = inb(0x60);
  handle_key(sc);
  outb(0x20, 0x20);
}
