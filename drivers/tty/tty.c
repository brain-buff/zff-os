#include "../../kernel/events/event.h"
#include "../video/vga.h"
#define BUFF_SIZE 1024

typedef struct {
  int pe;
  int pc;
  char buff[BUFF_SIZE];
} input_buff;

void init_input_buff(input_buff *ib) {
  input_buff empty = {0};
  *ib = empty;
  ib->pc = 0;
  ib->pe = BUFF_SIZE - 1;
}

static subscription_t kbd_sub = {
    .is_active = 1,
    .e_type = EVENT_KEYBOARD,
    .handler = tty_on_keyboard,
};

void tty_init(void) {
  subscribe(&kbd_sub); // ← регистрация в шине
}

void add_c(char c, input_buff *ib) {
  if (ib->pc == BUFF_SIZE) {
    return;
  }
  ib->buff[ib->pc] = c;
  ib->pc++;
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

void print_state(const char *action, const input_buff *ib) {
  // printf("%-18s -> \"", action);

  for (int i = 0; i < ib->pc; i++) {
    // putchar(ib->buff[i]);
  }

  for (int i = ib->pe + 1; i < BUFF_SIZE; i++) {
    // putchar(ib->buff[i]);
  }

  // printf("\"  (pc=%zu, pe=%zu)\n", ib->pc, ib->pe);
}

void draw_buff(int start_x, int y) {
  input_buff s;
  init_input_buff(&s);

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
