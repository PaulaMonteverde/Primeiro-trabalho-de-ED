#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "priority_queue_vector.h"
#include "vector.h"

struct PriorityQueue{
    Vector *v;
    int (*cmp_fn)(const void*, const void*);
};

PriorityQueue *pq_constructor(int cmp_fn(const void *, const void *)){
    PriorityQueue *pq = (PriorityQueue*)calloc(1, sizeof(PriorityQueue));
    pq->v = vector_construct();
    pq->cmp_fn =  cmp_fn;
    return pq;
}
void pq_push(PriorityQueue *pq, void *item){
    vector_push_back(pq->v, item);
}
void* pq_pop(PriorityQueue *pq){
    int idx;
    idx = vector_argmax(pq->v, pq->cmp_fn);
    return vector_remove(pq->v, idx);
}
int pq_size(PriorityQueue *pq){
    return vector_size(pq->v);
}
void pq_destroy(PriorityQueue *pq){
    vector_destroy(pq->v);
    free(pq);
}