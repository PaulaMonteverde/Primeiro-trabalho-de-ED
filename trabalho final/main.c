#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "deque.h"
#include "heap.h"
#include "priority_queue_vector.h"
#include "programa.h"
#include "vector.h"

int main()
{
    int n;
    scanf("%d", &n);
    char nome[64];
    char tipo[5];
    int prioridade, carga, inicio;

    Vector *programas = vector_construct();

    Deque *realTime = deque_construct();
    Heap *OperationalSistem = heap_constructor(programa_compare_SO);
    Heap *User = heap_constructor(programa_compare_USER);

    for (int i = 0; i < n; i++)
    {
        scanf("%s %s %d %d %d", nome, tipo, &prioridade, &carga, &inicio);
        Programa *p = programa_construct(nome, tipo, prioridade, carga, inicio);
        vector_push_back(programas, p);
    }

    int flagSO = 1;
    int flagUser = 0;
    int posicaoloop = 0;
    
    while (1)
    {
        //acha os programas que começam na interação zero e coloca cada um na respectiva fila;
        if (vector_size(programas))
        {
            for (int i = 0; i < vector_size(programas); i++)
            {
                Programa *p = vector_get(programas, i);

                if (strcmp(programa_get_tipo(p), "RT") == 0)
                {
                    if (programa_get_inicio(p) == posicaoloop)
                    {
                        p = vector_remove(programas, i);
                        i--;
                        deque_push_back(realTime, p);
                    }
                }
                else if (strcmp(programa_get_tipo(p), "SO") == 0)
                {
                    if (programa_get_inicio(p) == posicaoloop)
                    {
                        p = vector_remove(programas, i);
                        i--;
                        heap_push(OperationalSistem, p);

                    }
                }
                else if (strcmp(programa_get_tipo(p), "USER") == 0)
                {
                    if (programa_get_inicio(p) == posicaoloop)
                    {
                        p = vector_remove(programas, i);
                        i--;
                        heap_push(User, p);

                    }
                }
            }
        }

        if(deque_get_size(realTime) == 0 && heap_size(OperationalSistem)==0 && heap_size(User)==0){
            break;
        }

        if (deque_is_empty(realTime)){
            
            if (flagSO == 1 && heap_size(OperationalSistem)>0){
                
                Programa *p = (Programa*) heap_pop(OperationalSistem);
                programa_decrementa_Carga(p);
                programa_set_utima_uso(p, posicaoloop);

                if (programa_get_carga (p) == 0){
                    printf("%s %d\n", programa_get_nome(p), posicaoloop);
                    programa_destroy(p);
                }else{
                    heap_push(OperationalSistem, p);
                }

                flagSO = 0;
                flagUser = 1;

            }else if(flagSO == 1 && (heap_size(OperationalSistem) == 0)){
                
                Programa *p = (Programa*)heap_pop(User);
                programa_decrementa_Carga(p);
                programa_set_utima_uso(p, posicaoloop);

                if (programa_get_carga (p) == 0){
                    printf("%s %d\n", programa_get_nome(p), posicaoloop);
                    programa_destroy(p);
                }else{
                    heap_push(User, p);
                }

                flagSO = 1;
                flagUser = 0;
            }else if (flagUser == 1 && (heap_size(User)>0)){

                Programa *p = (Programa*)heap_pop(User);
                programa_decrementa_Carga(p);
                programa_set_utima_uso(p, posicaoloop);

                if (programa_get_carga (p) == 0){
                    printf("%s %d\n", programa_get_nome(p), posicaoloop);
                    programa_destroy(p);
                }else{
                    heap_push(User, p);
                }

                flagSO = 1;
                flagUser = 0;

            }else if(flagUser == 1 && (heap_size(User) == 0)){
                Programa *p = (Programa*)heap_pop(OperationalSistem);
                programa_decrementa_Carga(p);
                programa_set_utima_uso(p, posicaoloop);

                if (programa_get_carga (p) == 0){
                    printf("%s %d\n", programa_get_nome(p), posicaoloop);
                    programa_destroy(p);
                }else{
                    heap_push(OperationalSistem, p);
                }

                flagSO = 0;
                flagUser = 1;
            }


        }else {
            Programa *p = (Programa*)deque_pop_front(realTime);
            programa_decrementa_Carga(p);
            programa_set_utima_uso(p, posicaoloop);
            if (programa_get_carga (p) == 0){
                printf("%s %d\n", programa_get_nome(p), posicaoloop);
                programa_destroy(p);

            }else{   
                deque_push_back(realTime, p);
            }

        }

        posicaoloop++;
    }



    deque_print(realTime, programa_print);
    heap_print(OperationalSistem, programa_print);
    heap_print(User, programa_print);
    deque_destroy(realTime);
    heap_destroy(OperationalSistem);
    heap_destroy(User);
    vector_destroy(programas);


    return 0;
}
