#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "programa.h"

struct programa{
    char *nome;
    char *tipo;
    int id;
    int n_prioridade;
};

Programa* programa_constructor(const char *name, const char* type, int id, int priority){
    
    Programa *p = (Programa*)calloc(1, sizeof(Programa));
    p->nome = (char*)calloc(32, sizeof(char));
    p->tipo = (char*)calloc(32, sizeof(char));
    strncpy(p->nome, name, 32);
    strncpy(p->tipo, type, 32);
    p->id = id;
    p->n_prioridade = priority;
    return p;

}
const char* programa_get_name(Programa *prog){
    return prog->nome;
}
const char* programa_get_type(Programa *prog){
    return prog->tipo;
}
int programa_get_id(Programa *prog){
    return prog->id;
}
int programa_get_priority(Programa *prog){
    if (prog == NULL){
        printf("ERRO em get_prioridade\n");
        exit(1);
    }
    return prog->n_prioridade;
}
int compare_program_priority(const void *p1, const void *p2){
    int n_p1 = programa_get_priority((Programa*)p1);
    int n_p2 = programa_get_priority((Programa*)p2);
    
    if (n_p1 < n_p2){
        return -1;
    }

    if (n_p1 > n_p2){
        return 1;
    }

    return 0;

}
void programa_destructor(Programa *prog){
    if (prog){
        if (prog->nome){
            free(prog->nome);
        }
        if (prog->tipo){
            free(prog->tipo);
        }
        free(prog);
    }
}

void print_programa(void *element){
    Programa *prog = (Programa *)element;
    printf("%s %s %d %d\n", prog->nome, prog->tipo, prog->id, prog->n_prioridade);
}