#ifndef _PROGRAMA_H_
#define _PROGRAMA_H_

typedef struct programa Programa;

Programa* programa_constructor(const char *name, const char* type, int id, int priority);
const char* programa_get_name(Programa *prog);
const char* programa_get_type(Programa *prog);
int programa_get_id(Programa *prog);
int programa_get_priority(Programa *prog);
int compare_program_priority(const void *p1, const void *p2);
void print_programa(void *element);
void programa_destructor(Programa *prog);

#endif