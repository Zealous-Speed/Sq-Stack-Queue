#ifndef SQ_QUEUE_H
#define SQ_QUEUE_H

typedef struct qnode {
    char *str;
    struct qnode *next;
} qnode;

typedef struct {
    qnode *front;
    qnode *rear;
    int size, len;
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
