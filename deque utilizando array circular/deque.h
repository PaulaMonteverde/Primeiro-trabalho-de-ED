
#ifndef _DEQUE_H_
#define _DEQUE_H_


typedef struct Deque Deque;

Deque *deque_construct();
void deque_resize(Deque *f);
int deque_is_empty(Deque *f);
int deque_is_full(Deque *f);
void deque_push_back(Deque *f, int item);
void deque_push_front(Deque *f, int item);
int deque_pop_back(Deque *f);
int deque_pop_front(Deque *f);
void deque_destroy(Deque *f);
int deque_get(Deque *d, int idx);

#endif