#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "programa.h"
#include "vector.h"
#include "heap.h"

Programa *create_programa()
{
    char name[32];
    char tipo[32];
    int id;
    int n_prioridade;

    scanf("%s", name);
    scanf("%s", tipo);
    scanf("%d", &id);
    scanf("%d", &n_prioridade);


    return programa_constructor(name, tipo, id, n_prioridade);
}

int main (){
    int n_operacoes;
    Heap *heap = heap_constructor(compare_program_priority);
    scanf("%d", &n_operacoes);

    for (int i=0; i<n_operacoes; i++){
        Programa *prog = create_programa();
        heap_push(heap, prog);
        //printf ("aqui\n");
    }

    //printf("saiu\n");


    heap_print(heap, print_programa);
    
    heap_destroy(heap);
    
    return 0;
}