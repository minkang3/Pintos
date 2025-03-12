#include "threads/mlfq.h"

static struct mlfq;

void mlfq_init() {
  for (int i = PRI_MIN; i < PRI_MAX; ++i) {
    queue_init(&mlfq.queues[0], i);
  }
}

void queue_init(struct queue* q, int priority) {
  queue->priority = priority;
  queue->ready = false;
  list_init(&queue->fifo);
}
