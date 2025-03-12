#include "threads/mlfq.h"
#include "threads/mlfq_pq.h"
#include "threads/priority_queue.h"

static struct mlfq mlfq;
static priority_queue temp_ready_queue;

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

  load_avg = 0;
  ready_threads = 0;

  // TEMP
  pq_init(&temp_ready_queue);
}

void mlfq_add(struct thread* t) {
  //return; // maybe add to ready_threads here
  // subtract on thread_block();

  // temp
  pq_add(&temp_ready_queue, t);
  ready_threads++;
}

bool mlfq_empty(void) {
  // TEMP
  return pq_empty(&temp_ready_queue);
}

struct thread* mlfq_get_next(void) {
  return pq_pop_front(&temp_ready_queue);
}

void update_load_avg(void) {
  load_avg =  fp_add(
	        fp_mult(
		  fp_from_frac(59, 60),
		  load_avg), 
		fp_mult_int(
		  fp_from_frac(1, 60),
		  ready_threads));
}
