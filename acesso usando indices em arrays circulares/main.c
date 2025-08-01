#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "deque.h"

int main() {
    int n;
    scanf("%d", &n);

    Deque *deque = deque_construct();

    for (int i = 0; i < n; i++) {
        char comando[20];
        int item;

        scanf("%s", comando);

        if (strcmp(comando, "PUSH_FRONT") == 0) {

            scanf("%d", &item);
            deque_push_front(deque, item);

        } else if (strcmp(comando, "PUSH_BACK") == 0) {

            scanf("%d", &item);
            deque_push_back(deque, item);

        } else if (strcmp(comando, "POP_FRONT") == 0) {
            item = deque_pop_front(deque);
            printf("%d\n", item);
        } else if (strcmp(comando, "POP_BACK") == 0) {
            item = deque_pop_back(deque);
            printf("%d\n", item);
            
        } else if (strcmp(comando, "GET") == 0){
            int idx;
            scanf("%d", &idx);
            item = deque_get(deque, idx);
            printf("%d\n", item);
        }
    }

    deque_destroy(deque);
    return 0;
}