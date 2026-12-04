#include "event.h"
#define EVENT_QUEUE_SIZE 64

typedef struct {
  event_t items[EVENT_QUEUE_SIZE];
  volatile unsigned int head;
  volatile unsigned int tail;
  volatile unsigned int dropped;
} event_queue_t;

static event_queue_t q;

void event_queue_init(void) {
  q.head = 0;
  q.tail = 0;
  q.dropped = 0;
}

int event_queue_push(const event_t *ev) {
  unsigned int next = (q.tail + 1) % EVENT_QUEUE_SIZE;

  if (next == q.head) {
    q.dropped++;
    return -1;
  }

  q.items[q.tail] = *ev;
  __asm__ volatile("" ::: "memory");
  q.tail = next;
  return 0;
}

int event_queue_pop(event_t *out) {
  if (q.head == q.tail)
    return -1;

  *out = q.items[q.head];
  __asm__ volatile("" ::: "memory");
  q.head = (q.head + 1) % EVENT_QUEUE_SIZE;
  return 0;
}

int event_queue_empty(void) { return q.head == q.tail; }
