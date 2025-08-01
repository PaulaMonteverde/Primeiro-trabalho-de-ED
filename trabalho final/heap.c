#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "heap.h"
#include "vector.h"

struct Heap{
    Vector *v;
    int (*cmp_fn)(const void *, const void *);
};

Heap* heap_constructor(int (*cmp_fn)(const void *, const void *)){
    Heap *hp = (Heap*)calloc(1, sizeof(Heap));
    hp->v = vector_construct();
    hp->cmp_fn = cmp_fn;
    return hp;
}

int heap_pai(int i){
    return (i-1)/2;
}
int heap_filho_esquerdo(int i){
    return (2*i) + 1;
}
int heap_filho_direito(int i){
    return (2*i) + 2;
}

void swap(void** p1, void** p2){
    void* aux = *p1;
    *p1 = *p2;
    *p2 = aux;
}

void heapfy_up(Heap* heap, int i){
    while (i > 0) {
        int parent = heap_pai(i);
        void* atual = vector_get(heap->v, i);
        void* pai = vector_get(heap->v, parent);

        // Verifica se a relação de heap é violada
        if (heap->cmp_fn(pai, atual) < 0) {
            // Troca o elemento com o pai
            vector_swap(heap->v, parent, i);
            i = parent; // Atualiza o índice para continuar subindo
        } else {
            break; // Propriedade da heap está satisfeita
        }
    }
}

int heap_size(Heap *heap){
    return vector_size(heap->v);
}

void heap_push(Heap *heap, void *data){
    vector_push_back(heap->v, data);    
    heapfy_up(heap, vector_size(heap->v)-1);
}



void heapfy_down(Heap *heap, int i){
    int left, right, largest;

    while (1) {
        left = heap_filho_esquerdo(i);
        right = heap_filho_direito(i);
        largest = i;

        

        // Verifica se o filho esquerdo é maior
        if (left < vector_size(heap->v) && heap->cmp_fn(vector_get(heap->v, largest), vector_get(heap->v, left)) < 0) {
            largest = left;
        }

        // Verifica se o filho direito é maior
        if (right < vector_size(heap->v) && heap->cmp_fn(vector_get(heap->v, largest), vector_get(heap->v, right)) < 0) {
            largest = right;
        }
        // Se o maior elemento for diferente do índice atual, faça a troca
        if (largest != i) {
            vector_swap(heap->v, i, largest);
            i = largest; // Continua no novo índice
        } else {
            break; // A propriedade da heap foi restaurada
        }
    }
}

void *heap_pop(Heap *heap){
    if (heap_size(heap) == 0){
        printf("Erro em heap_pop");
        return NULL;
    }

    vector_swap(heap->v, 0, vector_size(heap->v) -1);
    void* removido = vector_pop_back(heap->v);
    heapfy_down(heap, 0);

    return removido;

}
void heap_destroy(Heap *heap){
    vector_destroy(heap->v);
    free(heap);
}

void heap_print(Heap *heap, void (*print_element) (void*)){
    vector_print(heap->v, print_element);
}


