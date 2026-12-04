#ifndef KERNEL_EVENT_QUEUE_H
#define KERNEL_EVENT_QUEUE_H

#include "event.h"

#define EVENT_QUEUE_SIZE 64

typedef struct {
  event_t items[EVENT_QUEUE_SIZE];
  volatile unsigned int head;
  volatile unsigned int tail;
  volatile unsigned int dropped;
} event_queue_t;

void event_queue_init(void);
int event_queue_push(const event_t *ev);
int event_queue_pop(event_t *out);
int event_queue_empty(void);

#endif
