#include <stdio.h>
#include "thread.h"

#define HEAP_SIZE 256

// Array of thread pointers, will be used as a binary heap
static struct thread* heap_arr[HEAP_SIZE];

// Max elements of the current heap array
static int heap_cap;
// Current number of elements in the heap
static int heap_size;

void priority_queue_init() {
  heap_cap = HEAP_SIZE;
  heap_size = 0;
}

/*
void upsize_heap() {
  struct thread** new_heap_arr = malloc(heap_cap * 2 * sizeof(struct thread*));
  if (new_heap_arr == NULL) {
    printf("Error allocating more space for heap array");
    return;
    //abort();
  }
  heap_cap *= 2;
  for (int i = 0; i < heap_size; ++i) {
    new_heap_arr[i] = heap_arr[i];
  }
  free(heap_arr);
  heap_arr = new_heap_arr;
}
*/

int parent(int child) {
  return (child - (child % 2 ? 1 : 2)) / 2;
}

void heap_swap(int a, int b) {
  struct thread* temp = heap_arr[a];
  heap_arr[a] = heap_arr[b];
  heap_arr[b] = temp;
}

void priority_queue_add(struct thread* t) {
  int child;
  if (heap_size == heap_cap)
    return;

  heap_arr[heap_size] = t;

  child = heap_size;
  heap_size++;

  while (child != 0 && heap_arr[parent(child)]->priority < heap_arr[child]->priority) {
    heap_swap(child, parent(child));
    child = parent(child);
  }
}

void reheapify(int index) {
  int l = index * 2 + 1;
  int r = index * 2 + 2;
  int largest = index;

  if (l < heap_size && heap_arr[l]->priority > heap_arr[largest]->priority)
    largest = l;
  if (r < heap_size && heap_arr[r]->priority > heap_arr[largest]->priority)
    largest = r;

  if (largest != index) {
    heap_swap(index, largest);
    reheapify(largest);
  }
}

void print_priority_queue() {
  printf("[");
  for (int i = 0; i < heap_size; ++i) {
    printf("%d, ", heap_arr[i]->priority);
  }
  printf("]\n");
}

struct thread* priority_queue_pop_front() {
  struct thread* ret = heap_arr[0];
  heap_arr[0] = heap_arr[--heap_size];
  reheapify(0);

  return ret;
}

int get_highest_priority() {
  return (heap_size > 0) ? heap_arr[0]->priority : PRI_MIN - 1;
}

bool priority_queue_empty() {
  return heap_size == 0;
}
