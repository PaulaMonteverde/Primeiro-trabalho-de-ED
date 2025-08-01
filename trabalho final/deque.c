#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

struct Deque{
    void** data;
    int size;
    int capacity;
    int start;
    int end;
};

Deque *deque_construct(){

    Deque *dq = (Deque*)malloc(sizeof(Deque));
    if (dq == NULL){
        printf("Erro ao alocar o deque\n");
        exit(1);
    }

    dq->capacity = 4;
    dq->data = (void**)calloc(dq->capacity, sizeof(void*));  

     if (dq->data == NULL){
        printf("Erro ao alocar o deque->data\n");
        exit(1);
    }

    dq->start =0;
    dq->end = 0;
    dq->size = 0;

    return dq;

}

int deque_is_empty(Deque *f){
    if (f->size == 0){
        return 1;
    }else {
        return 0;
    }
}
int deque_is_full(Deque *f){
    return f->size == f->capacity;
}

void deque_resize(Deque *f) {
    int newCapacity = f->capacity * 2; 
    void**newArray = (void**)calloc(newCapacity, sizeof(void*));
    if (newArray == NULL){
        printf("erro ao redimensionar o deque\n");
        exit(EXIT_FAILURE);
    }

    
    for (int i = 0; i < f->size; i++) {
        newArray[i] = f->data[(f->start + i) % f->capacity];
    }

    free(f->data);
    f->data = newArray;
    f->start = 0;  
    f->end = f->size; 
    f->capacity = newCapacity;
}



void deque_push_back(Deque *f, void* item){
    if(deque_is_full(f)){
        deque_resize(f);
    }

    f->data[f->end] = item;
    f->end = (f->end + 1) % f->capacity;
    f->size++;

}

void deque_push_front(Deque *f, void* item){
    if(deque_is_full(f)){
        deque_resize(f);
    }

    f->start = (f->start - 1 + f->capacity) % f->capacity;
    f->data[f->start] = item;
    f->size++;
}

void* deque_pop_back(Deque *f){
    if (deque_is_empty(f)) {
        printf("Erro! Deque vazio!\n");
        return NULL; 
    }

    f->end = (f->end - 1 + f->capacity) % f->capacity;
    void* item = f->data[f->end];
    f->size--;

    return item;
}


void* deque_pop_front(Deque *f){
    if(deque_is_empty(f)){
        printf ("Erro! Deque vazio!\n");
        return NULL; 

    }

    void* item = f->data[f->start];
    f->start = (f->start + 1) % f->capacity;
    f->size--;

    return item;
}

void deque_destroy(Deque *f) {
    if (f != NULL) {
        free(f->data);
        free(f);
    }
}

void* deque_get(Deque *f, int idx){
    if (f == NULL) {
        printf("Deque não inicializado!\n");
        return NULL; 

    }

    if (idx >= 0 && idx < f->size) {
        return f->data[(f->start + idx) % f->capacity];
    } else {
        printf("Índice fora dos limites do deque\n");
        return NULL; 

    }
}

void deque_print(Deque *f, void (*print_element) (void*)){
    for (int i = 0; i < f->size; i++) {
        print_element(f->data[i]); 
    }
}

int deque_get_size(Deque *f){
    return f->size;
}


