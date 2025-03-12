#include "threads/mlfq.h"
#include "threads/mlfq_pq.h"

static struct mlfq mlfq;

void mlfq_init() {
  for (int i = PRI_MIN; i < PRI_MAX; ++i) {
    mlfq_queue_init(&mlfq.queues[0], i);
  }
  mpq_init(&mlfq.mpq);
}

void mlfq_queue_init(struct queue* q, int priority) {
  q->priority = priority;
  q->ready = false;
  list_init(&q->fifo);
}

void mlfq_add(struct thread* t) {
  return;
}
