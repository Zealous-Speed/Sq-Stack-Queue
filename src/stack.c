#include "stack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Stack InitStack(int n) {
    Stack s = (Stack) malloc(sizeof(*s));
    if (!s) {
        printf("内存空间不足，请稍后重试！\n");
        return NULL;
    }
    s->list = (char **) malloc(sizeof(char *) * n);
    if (!s->list) {
        printf("内存空间不足，请稍后重试！\n");
        free(s);
        return NULL;
    }
    s->top = s->list;
    s->size = n;
    return s;
}

int Push(Stack s, char *e) {
    if (s->top - s->list == s->size) {
        printf("停车场（栈）已满！\n");
        return 0;
    }
    char *p = (char *) malloc(strlen(e) + 1);
    if (!p) {
        printf("内存空间不足，请稍后重试！\n");
        return -1;
    }
    strcpy(p, e);
    *s->top = p;
    s->top++;
    return 1;
}

int Pop(Stack s, char *e) {
    if (s->top - s->list <= 0) {
        printf("停车场（栈）为空！\n");
        return 0;
    }
    strcpy(e, *(s->top - 1));
    s->top--;
    free(*s->top);
    return 1;
}

int empty_s(Stack s) {
    return s->top == s->list;
}

int Locate_s(Stack s, char *e) {
    for (char **i = s->list; i < s->top; i++)
        if (strcmp(*i, e) == 0)
            return i - s->list;
    return -1;
}

void show_s(Stack s) {
    for (char **i = s->list; i < s->top; i++)
        printf("%d:%s\n", (int)(i - s->list + 1), *i);
}

void DestroyStack(Stack s) {
    for (char **i = s->list; i < s->top; i++)
        free(*i);
    free(s->list);
    free(s);
}
