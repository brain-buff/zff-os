#include "event.h"
#include "event_queue.h"

static subscription_t *subscriptions[MAX_SUBSCRIPTION] = {0};

void event_bus_init(void) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    subscriptions[i] = 0;
  }
}

int subscribe(subscription_t *s) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if (subscriptions[i] == 0) {
      s->_id = i + 1;
      subscriptions[i] = s;
      return 1;
    }
  }
  return -1;
}

int unsubscribe(subscription_t *s) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if (subscriptions[i] != 0 && s->_id == subscriptions[i]->_id) {
      subscriptions[i] = 0;
      return 1;
    }
  }
  return -1;
}

void event_emit(event_t *ev) {
  event_queue_push(ev);
}

void event_dispatch(event_t *ev) {
  for (int i = 0; i < MAX_SUBSCRIPTION; ++i) {
    if (subscriptions[i] != 0 && subscriptions[i]->is_active &&
        subscriptions[i]->e_type == ev->type) {
      subscriptions[i]->handler(ev);
    }
  }
}
