#ifndef SQ_QUEUE_H
#define SQ_QUEUE_H

typedef struct {
    int front, rear;
    int size;
    char **str;
} *Queue;

Queue InitQueue(int m);
int EnQueue(Queue q, char *e);
int DeQueue(Queue q, char *e);
int Front(Queue q, char *e);
int Locate_q(Queue q, char *e);
int empty_q(Queue q);
void show_q(Queue q);
void DestroyQueue(Queue q);

#endif //SQ_QUEUE_H
