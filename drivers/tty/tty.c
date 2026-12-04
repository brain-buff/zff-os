#include "../../kernel/events/event.h"
#include "../video/vga.h"
#define BUFF_SIZE 1024

typedef void (*key_handler_t)(unsigned char scan_code);

typedef struct {
  int pe;
  int pc;
  char buff[BUFF_SIZE];
} input_buff;

static input_buff pub_buff = {0}; // TODO: fiiiix static shit

//void init_input_buff(input_buff *ib) {
void init_input_buff() {
  input_buff empty = {0};
  pub_buff = empty;
  pub_buff.pc = 0;
  pub_buff.pe = BUFF_SIZE - 1;
}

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

void add_c(unsigned char c, input_buff *ib) {
  if (ib->pc == BUFF_SIZE) {
    return;
  }
  ib->buff[ib->pc] = c;
  ib->pc++;
}
void handle_default(unsigned char key) {
  unsigned char a_key = to_ascii(key);
  add_c(a_key, &pub_buff);
 }

key_handler_t bit_combo_table[8] = {
    [0] = handle_default,
};

void print_state(const input_buff *ib);

void tty_on_keyboard(event_t *ev) {
  unsigned char rkey = ev->data.keyboard.code;
  unsigned char modif = ev->data.keyboard.modif;
  unsigned char is_released = ev->data.keyboard.pressed;

  switch (rkey) {
  case 29:
    is_released ? (modif &= ~1) : (modif |= 1);
    break;
  case 16 ... 25:
  case 30 ... 38:
  case 44 ... 50:
    if (!is_released) {
      bit_combo_table[modif](rkey);
      print_state(&pub_buff);
      break;
    }
  }
}

static subscription_t kbd_sub = {
    .is_active = 1,
    .e_type = EVENT_KEYBOARD,
    .handler = tty_on_keyboard,
};

void tty_init(void) {
  init_input_buff(); // TODO fix this function (static shit)
  subscribe(&kbd_sub);
}



void m_left(input_buff *ib) {
  if (ib->pc == 0) {
    return;
  }
  ib->pc--;
  ib->buff[ib->pe] = ib->buff[ib->pc];
  ib->pe--;
}

void m_right(input_buff *ib) {
  ++ib->pe;
  ib->buff[ib->pc] = ib->buff[ib->pe];
  ++ib->pc;
}

void del_c(input_buff *ib) { ib->pc--; }

void print_state(const input_buff *ib) {
  int x = 0;

  for (int i = 0; i < ib->pc && x < 80; i++) {
    print_c(ib->buff[i], 7, x++, 0);
  }

  for (int i = ib->pe + 1; i < BUFF_SIZE && x < 80; i++) {
    print_c(ib->buff[i], 7, x++, 0);
  }
}

void draw_buff(int start_x, int y) {
  input_buff s;
  init_input_buff();

  add_c('h', &s);
  add_c('e', &s);
  add_c('l', &s);
  add_c('l', &s);
  add_c(' ', &s);

  add_c('h', &s);
  add_c('e', &s);
  add_c('l', &s);
  add_c('l', &s);
  add_c('o', &s);

  for (int i = 0; i < 5; i++) {
    m_left(&s);
  }

  int cur_x = start_x;

  for (int i = 0; i < s.pc; i++) {
    print_c(s.buff[i], 2, cur_x, y);
    cur_x++;
  }

  for (int i = s.pe + 1; i < BUFF_SIZE; i++) {
    print_c(s.buff[i], 2, cur_x, y);
    cur_x++;
  }
}

