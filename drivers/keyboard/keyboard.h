#ifndef DRIVERS_KEYBOARD_H
#define DRIVERS_KEYBOARD_H

typedef enum {
    KEY_A   = 30,
    KEY_ESC = 1,
    KEY_H   = 35
} KEYCODE;

typedef void (*key_handler_t)(unsigned char scan_code);

void kbd_handler_c(void);
void handle_key(unsigned char scancode);
void handle_default(unsigned char key);
unsigned char to_ascii(unsigned char ch);

#endif
