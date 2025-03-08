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

void cond_queue_init(struct bin_heap* queue) {
  heap_init(queue, thread_less);
}

void cond_queue_add(struct thread* t, struct bin_heap* queue) {
  heap_add((void*) t, queue);
}

struct thread* cond_queue_pop(struct bin_heap* queue) {
  return (struct thread*) heap_pop(queue);
}
