#include "synch_queues.h"
#include "priority_queue.h"

void sema_queue_init(struct bin_heap* queue) {
  heap_init(queue, thread_less);
}

void sema_queue_add(struct thread* t, struct bin_heap* queue) {
  heap_add((void*) t, queue);
}

struct thread* sema_queue_pop(struct bin_heap* queue) {
  return (struct thread*) heap_pop(queue);
}

bool cond_less(void* a, void*b) {
  struct semaphore* s1 = a;
  struct semaphore* s2 = b;

  int p1, p2;
  if (s1->queue.size > 0) {
    p1 = ((struct thread*)s1->queue.arr[0])->priority;
  } else {
    p1 = PRI_MIN;
  }
  if (s2->queue.size > 0) {
    p2 = ((struct thread*)s2->queue.arr[0])->priority;
  } else {
    p2 = PRI_MIN;
  }

  return p1 < p2;
}

void cond_queue_init(struct bin_heap* queue) {
  heap_init(queue, cond_less);
}

void cond_queue_add(struct semaphore* e, struct bin_heap* queue) {
  heap_add((void*) e, queue);
}

struct semaphore* cond_queue_pop(struct bin_heap* queue) {
  return (struct semaphore*) heap_pop(queue);
}
