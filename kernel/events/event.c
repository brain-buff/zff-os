#include "event.h"
#include "event_queue.h"

static subscription_t *subscriptions[MAX_SUBSCRIPTION] = {0};

void event_bus_init(void) {
  int id = 1;
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    subscription_t s = {.is_active = 0, ._id = id};
    subscriptions[i] = &s;
    ++id;
  }
}

int subscribe(subscription_t *s) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if (subscriptions[i]->is_active == 0) {
      s->_id = subscriptions[i]->_id;
      subscriptions[i] = s;
      return 1;
    }
  }
  return -1;
}

int unsubscribe(subscription_t *s) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if (s->_id == subscriptions[i]->_id) {
      subscriptions[i]->is_active = 0;
      return 1;
    }
  }
  return -1;
}

void event_emit(event_t *ev) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if ((subscriptions[i]->e_type = ev->type) && subscriptions[i]->is_active) {
      event_queue_push(ev);
    }
  }
}
