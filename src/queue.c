#include "queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Queue InitQueue(int m) {
    Queue q = (Queue) malloc(sizeof(*q));
    if (!q)
        return NULL;
    q->size = m + 1;
    q->front = 0;
    q->rear = 0;
    q->str = (char **)malloc(sizeof(char *) * q->size);
    if (!q->str) {
        printf("内存空间不足，请稍后重试！\n");
        free(q);
        return NULL;
    }
    return q;
}

int EnQueue(Queue q, char *e) {
    if ((q->rear + 1) % q->size == q->front) {
        printf("等待队列已满！\n");
        return 0;
    }
    char *p = (char *) malloc(strlen(e) + 1);
    if (!p)
        return -1;
    strcpy(p, e);
    q->str[q->rear] = p;
    q->rear = (q->rear + 1) % q->size;
    return 1;
}

int DeQueue(Queue q, char *e) {
    if (q->front == q->rear) {
        printf("队列为空，无法完成出队列操作！\n");
        return 0;
    }
    char *p = q->str[q->front];
    strcpy(e, p);
    free(p);
    q->front = (q->front + 1) % q->size;
    return 1;
}

int Front(Queue q, char *e) {
    if (q->front == q->rear) {
        printf("队列为空！\n");
        return 0;
    }
    char *p = q->str[q->front];
    strcpy(e, p);
    return 1;
}

int empty_q(Queue q) {
    return q->front == q->rear;
}

int Locate_q(Queue q, char *e) {
    int len = (q->rear - q->front + q->size) % q->size;
    int k = q->front;

    for (int i = 0; i < len; i ++) {
        if (strcmp(q->str[k], e) == 0)
            return i;
        k = (k + 1) % q->size;
    }
    return -1;
}

void show_q(Queue q) {
    int len = (q->rear - q->front + q->size) % q->size;
    int k = q->front;

    for (int i = 0; i < len; i ++) {
        printf("%d:%s\n", i + 1, q->str[k]);
        k = (k + 1) % q->size;
    }
}

void DestroyQueue(Queue q) {
    int len = (q->rear - q->front + q->size) % q->size;
    int k = q->front;

    for (int i = 0; i < len; i ++) {
        free(q->str[k]);
        k = (k + 1) % q->size;
    }
    free(q->str);
    free(q);
}
