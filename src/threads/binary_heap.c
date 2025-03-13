#include "binary_heap.h"

void heap_init(struct bin_heap* heap, less_func_t less_func, int cap) {
  heap->size = 0;
  heap->cap = cap;
  heap->less_func = less_func;
  heap->counter = 0;
}

int heap_parent(int child) {
  return (child - (child % 2 ? 1 : 2)) / 2;
}

void heap_swap(int a, int b, struct bin_heap* heap) {
  void* temp = heap->arr[a];
  heap->arr[a] = heap->arr[b];
  heap->arr[b] = temp;
}

void heapify_up(int child, struct bin_heap* heap) {
  int parent = heap_parent(child);
  while (child > 0 && heap->less_func(heap->arr[parent], heap->arr[child])) {
    heap_swap(child, parent, heap);
    child = parent;
    parent = heap_parent(child);
  }
}

void heap_thread_add(void* t, struct bin_heap* heap) {
  int child;
  if (heap->size == heap->cap)
    return;

  heap->arr[heap->size] = t;
  ((struct thread*)t)->timestamp = heap->counter++;

  child = heap->size;
  heap->size++;

  while (child != 0 && heap->less_func(heap->arr[heap_parent(child)], heap->arr[child])) {
    heap_swap(child, heap_parent(child), heap);
    child = heap_parent(child);
  }
}

void heap_add(void* t, struct bin_heap* heap) {
  int child;
  if (heap->size == heap->cap)
    return;

  heap->arr[heap->size] = t;

  child = heap->size;
  heap->size++;

  while (child != 0 && heap->less_func(heap->arr[heap_parent(child)], heap->arr[child])) {
    heap_swap(child, heap_parent(child), heap);
    child = heap_parent(child);
  }
}

void reheapify(int index, struct bin_heap* heap) {
  int l = index * 2 + 1;
  int r = index * 2 + 2;
  int largest = index;

  //if (l < heap->size && heap->arr[l]->priority > heap->arr[largest]->priority)
  if (l < heap->size && heap->less_func(heap->arr[largest], heap->arr[l]))
    largest = l;
  //if (r < heap->size && heap->arr[r]->priority > heap->arr[largest]->priority)
  if (r < heap->size && heap->less_func(heap->arr[largest], heap->arr[r]))
    largest = r;

  if (largest != index) {
    heap_swap(index, largest, heap);
    reheapify(largest, heap);
  }
}

void* heap_pop(struct bin_heap* heap) {
  if (heap->size <= 0) return NULL;
  void* ret = heap->arr[0];
  heap->arr[0] = heap->arr[--(heap->size)];
  reheapify(0, heap);

  return ret;
}

void* heap_peek(struct bin_heap* heap) {
  if (heap->size <= 0) return NULL;
  return heap->arr[0];
}

bool heap_empty(struct bin_heap* heap) {
  return heap->size == 0;
}

void heap_resort(struct bin_heap* heap) {
  for (int i = heap->size/2 - 1; i >= 0; --i) {
    reheapify(i, heap);
  }
}

void heap_update_elem(struct bin_heap* heap, void* elem) {
  for (int i = 0; i < heap->size; ++i) {
    if (heap->arr[i] == elem) {
      heapify_up(i, heap);
    }
  }
}
