#include "stack.h"
#include "queue.h"

#include <stdio.h>

int main(void) {
    Stack s = InitStack(100);
    Queue q = InitQueue(50);
    char str[2000];
    FILE *p = fopen("data/test.txt", "r");
    while (fscanf(p, "%s", str) != EOF) {
        Push(s, str);
        EnQueue(q, str);
    }
    show_s(s);
    show_q(q);
    return 0;
}

