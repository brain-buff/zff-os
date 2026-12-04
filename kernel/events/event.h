#ifndef KERNEL_EVENT_EVENT_H
#define KERNEL_EVENT_EVENT_H

#include <stdint.h>

#define MAX_SUBSCRIPTION 150

typedef enum { EVENT_KEYBOARD, EVENT_MOUSE, EVENT_NULL } event_type;

typedef struct {
  int code;
  unsigned char modif;
  unsigned char pressed;
} keyboard_event_t;

typedef struct {
  int16_t dx, dy;
  uint8_t buttons;
} mouse_event_t;

typedef struct {
  event_type type;
  union {
    keyboard_event_t keyboard;
    mouse_event_t mouse;
  } data;
} event_t;

typedef void (*event_handler_t)(event_t *);

typedef struct {
  int _id;
  int is_active;
  event_type e_type;
  event_handler_t handler;
} subscription_t;

void event_bus_init(void);
int subscribe(subscription_t *s);
int unsubscribe(subscription_t *s);
void event_emit(event_t *ev);
void event_dispatch(event_t *ev);

#endif
