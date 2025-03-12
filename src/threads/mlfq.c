#include "threads/mlfq.h"
#include "threads/mlfq_pq.h"
#include "threads/priority_queue.h"

extern struct list all_list;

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
  list_init(&q->lst);

  load_avg = 0;
  ready_threads = 0;

  // TEMP
  pq_init(&temp_ready_queue);
}

void mlfq_add(struct thread* t) {
  /*
  bool empty;
  int pri;
  ASSERT(t->status == THREAD_READY);
  pri = t->priority;
  empty = list_empty(&mlfq.queues[pri].lst);
  list_add(&mlfq.queues[pri].lst, t->elem);
  // BUT IT COULD BE EMPTY AND STILL IN THE PQ
  if (empty)
    mpq_add(&mlfq.queues[pri]), 
  */

  // temp
  pq_add(&temp_ready_queue, t);
  ready_threads++;
}

void mlfq_remove(struct thread* t) {
  list_remove(&t->elem);
}

bool mlfq_empty(void) {
  // TEMP
  return pq_empty(&temp_ready_queue);
}

struct thread* mlfq_get_next(void) {
  /*
  ASSERT (!mpq_empty(&mlfq.mpq));
  struct queue* queue = mpq_peek_front(&mlfq.mpq); // TODO implement peek front
  // Ignore and pop off empty lists
  while (list_empty(&queue->lst)) {
    mpq_pop_front(&mlfq.mpq);
    if (mpq_empty(&mlfq.mpq))
      return NULL;
    queue = mpq_peek_front(&mlfq.mpq);
  }

  struct thread *next = list_entry (list_pop_front(lst), struct thread, allelem);
  if (list_empty(lst)) {
    mqp_pop_front(&mlfq.mpq);
  }

  return next;
  */

  // TEMP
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

void recalc_recent_cpu_all(void) {
  struct list_elem *e;

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e)) {
    struct thread *t = list_entry (e, struct thread, allelem);
    recalc_recent_cpu(t);
  }
}

void recalc_recent_cpu(struct thread* t) {
  fixed_point coeff = fp_div(2 * load_avg, fp_add(2 * load_avg, 1));
  t->recent_cpu = fp_add_int(fp_mult(coeff, t->recent_cpu), t->nice);
}

int calc_pri(struct thread* t) {
  int prev_priority, priority;
  prev_priority = t->priority;
  priority = PRI_MAX - fp_to_int(t->recent_cpu / 4) - (t->nice * 2);

  t->priority = priority;

  if (t->priority != prev_priority && t->status == THREAD_READY) {
    mlfq_remove(t);
    mlfq_add(t);
  }

  return priority;
}

void recalc_priority_all(void) {
  struct list_elem *e;

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e)) {
    struct thread *t = list_entry (e, struct thread, allelem);
    calc_pri(t);
  }
}
