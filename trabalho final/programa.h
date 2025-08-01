#ifndef _PROGRAMA_H
#define _PROGRAMA_H

typedef struct Programa Programa;

Programa* programa_construct(char *nome, char *tipo, int prioridade, int carga, int inicio);
void programa_destroy(Programa *p);
void programa_print(void* element);
char* programa_get_tipo(Programa *p);
int programa_compare_SO(const void *programa1, const void *programa2);
int programa_compare_USER(const void *programa1, const void *programa2);
int programa_get_inicio(Programa *p);
void programa_decrementa_Carga(Programa* p);
void programa_set_utima_uso(Programa *p, int idx);
int programa_get_carga(Programa *p);
char* programa_get_nome(Programa *p);




#endif
