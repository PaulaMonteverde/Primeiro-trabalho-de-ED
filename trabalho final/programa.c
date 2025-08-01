#include "programa.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


struct Programa{
    char* nome;
    char* tipo;
    int prioridade;
    int carga;
    int utimoUso;
    int inicio;
};

Programa* programa_construct(char *nome, char *tipo, int prioridade, int carga, int inicio){
    Programa *p = (Programa*)calloc(1, sizeof(Programa));
    p->nome = (char*)calloc(64, sizeof(char));
    p->tipo = (char*)calloc(5, sizeof(char));

    strncpy(p->nome, nome, 64);
    strncpy(p->tipo, tipo, 5);

    p->prioridade = prioridade;
    p->carga = carga;
    p->inicio = inicio;
    p->utimoUso = -1;

    return p;

}

void programa_destroy(Programa *p){
    if (p != NULL){
        free(p->nome);
        free(p->tipo);
        free(p);
    }
}

void programa_print(void *element){
    Programa *p = (Programa *)element;
    printf ("%s %s %d %d %d\n", p->nome, p->tipo, p->prioridade, p->carga, p->inicio);
}

char* programa_get_tipo(Programa *p){
    return p->tipo;
}

int programa_compare_SO(const void *programa1, const void *programa2){
    Programa *p1 = (Programa*) programa1;
    Programa *p2 = (Programa*) programa2;

    if (p1->prioridade > p2->prioridade){
        return 1;
    }else if (p1->prioridade < p2->prioridade){
        return -1;
    }else {
        if (p1->carga > p2->carga){
            return -1;
        }else if(p1->carga < p2->carga){
            return 1;
        }else {
            return (-1) * strcmp(p1->nome, p2->nome);
        }
    }

}

int programa_compare_USER(const void *programa1, const void *programa2){
    Programa *p1 = (Programa*) programa1;
    Programa *p2 = (Programa*) programa2;

    if (p1->prioridade > p2->prioridade){
        return 1;
    }else if (p1->prioridade < p2->prioridade){
        return -1;
    }else {
        if (p1->utimoUso > p2->utimoUso){
            return -1;
        }else if(p1->utimoUso < p2->utimoUso){
            return 1;
        }else {
            return (-1) * strcmp(p1->nome, p2->nome);

        }
    }
}

int programa_get_inicio(Programa *p){
    return p->inicio;
}

void programa_decrementa_Carga(Programa* p){
    p->carga--;
}

void programa_set_utima_uso(Programa *p, int idx){
    p->utimoUso = idx;
}

int programa_get_carga(Programa *p){
    return p->carga;
}

char* programa_get_nome(Programa *p){
    return p->nome;
}


