#include "threads/mlfq.h"
#include "threads/mlfq_pq.h"
#include "threads/priority_queue.h"
#include "threads/interrupt.h"

extern struct list all_list;

static struct mlfq mlfq;

void mlfq_init() {
  load_avg = 0;
  ready_threads = 0;

  for (int i = 0; i < 64; ++i) {
    mlfq_queue_init(&mlfq.queues[i], i);
  }
  mpq_init(&mlfq.mpq);
}

void mlfq_queue_init(struct queue* q, int priority) {
  q->priority = priority;
  //q->ready = false;
  list_init(&q->lst);
  q->active = false;
}

void mlfq_add(struct thread* t) {
  int pri;
  ASSERT(t->status == THREAD_READY);
  pri = t->priority;
  list_push_back(&mlfq.queues[pri].lst, &t->elem);

  // Add queue if not already added
  if (!mlfq.queues[pri].active)
    mpq_add(&mlfq.mpq, &mlfq.queues[pri]);
}

void mlfq_remove(struct thread* t) {
  list_remove(&t->elem);
}

bool mlfq_empty(void) {
// TODO Maybe instead of this, pop all empty queues first
// and only return true if after that its empty
  struct queue* queue;
  while (!mpq_empty(&mlfq.mpq)) {
    queue = mpq_peek_front(&mlfq.mpq);
    if (!list_empty(&queue->lst))
      return false;
    mpq_pop_front(&mlfq.mpq);
  }
  return true;
}

struct thread* mlfq_get_next(void) {
  struct queue* queue;
  struct thread* next;
  ASSERT (!mpq_empty(&mlfq.mpq));
  queue = mpq_peek_front(&mlfq.mpq);

  // Ignore and pop off empty lists
  while (list_empty(&queue->lst)) {
    mpq_pop_front(&mlfq.mpq);
    if (mpq_empty(&mlfq.mpq))
      return NULL;
    queue = mpq_peek_front(&mlfq.mpq);
  }

  next = list_entry (list_pop_front(&queue->lst), struct thread, elem);
  if (list_empty(&queue->lst)) {
    mpq_pop_front(&mlfq.mpq);
  }

  return next;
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
  enum intr_level old_level = intr_disable();

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e)) {
    struct thread *t = list_entry (e, struct thread, allelem);
    recalc_recent_cpu(t);
  }

  intr_set_level(old_level);
}

void recalc_recent_cpu(struct thread* t) {
  fixed_point coeff = fp_div(2 * load_avg, fp_add_int(2 * load_avg, 1));
  t->recent_cpu = fp_add_int(fp_mult(coeff, t->recent_cpu), t->nice);
}

static inline bool
is_interior (struct list_elem *elem)
{
  return elem != NULL && elem->prev != NULL && elem->next != NULL;
}

int calc_pri(struct thread* t) {
  int prev_priority;
  prev_priority = t->priority;
  t->priority = PRI_MAX - fp_to_int(t->recent_cpu / 4) - (t->nice * 2);

  if (t->priority < PRI_MIN)
    t->priority = PRI_MIN;
  else if (t->priority > PRI_MAX)
    t->priority = PRI_MAX;

  if (t->priority != prev_priority && t->status == THREAD_READY) {
    if (is_interior(&t->elem))
      mlfq_remove(t);
    mlfq_add(t);
  }

  return t->priority;
}

void recalc_priority_all(void) {
  struct list_elem *e;
  enum intr_level old_level = intr_disable();

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e)) {
    struct thread *t = list_entry (e, struct thread, allelem);
    calc_pri(t);
  }

  intr_set_level(old_level);
}
