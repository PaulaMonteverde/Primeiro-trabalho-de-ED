#ifndef HEAP_H
#define HEAP_H

typedef struct heap Heap;

Heap *heap_constructor(int (*cmp_fn)(const void *, const void *));
int heap_pai(int i);
int heap_filho_esquerdo(int i);
int heap_filho_direito(int i);
void swap(void** p1, void** p2);
void heap_push(Heap *heap, void *data);
void heapfy_up(Heap* heap, int i);
void heapfy_down(Heap *heap, int i);
int heap_size(Heap *heap);
void *heap_pop(Heap *heap);
void heap_print(Heap *heap, void (*print_element) (void*));
void heap_destroy(Heap *heap);

#endif 