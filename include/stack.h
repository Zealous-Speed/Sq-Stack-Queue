#ifndef SQ_STACK_H
#define SQ_STACK_H

typedef struct {
    char ** top;
    char ** list;
    int size;
} *Stack;

Stack InitStack(int n);
int Push(Stack s, char *e);
int Pop(Stack s, char *e);
int empty_s(Stack s);
int Locate_s(Stack s, char *e);
void show_s(Stack s);
void DestroyStack(Stack s);

#endif
