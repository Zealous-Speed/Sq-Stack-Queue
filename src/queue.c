#include "queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Queue InitQueue(int m) {
    Queue q = (Queue)malloc(sizeof(*q));
    if (!q)
        return NULL;
    else {
        q->front = (qnode *)malloc(sizeof(qnode));
        q->rear = q->front;
        q->front->str = NULL;
        q->front->next = NULL;
        q->size = m;
        q->len = 0;
        return q;
    }
}

int EnQueue(Queue q, char * e) {
    if (q->len == q->size) {
        printf("等待队列已满！\n");
        return 0;
    }
    qnode *p = (qnode *)malloc(sizeof(qnode));
    if (!p)
        return -1;
    else {
        p->str = (char *)malloc(strlen(e) + 1);
        p->next = NULL;
        strcpy(p->str, e);
        q->rear->next = p;
        q->rear = p;
        q->len ++;
        return 1;
    }
}

int DeQueue(Queue q, char *e) {
    if (q->front == q->rear) {
        printf("队列为空，无法完成出队列操作！\n");
        return 0;
    }
    else {
        qnode * p = q->front->next;
        strcpy(e, p->str);
        q->front->next = p->next;
        if (q->rear == p)
            q->rear = q->front;
        free(p->str);
        free(p);
        q->len --;
        return 1;
    }
}

int Front(Queue q, char *e) {
    if (q->front == q->rear) {
        printf("队列为空！\n");
        return 0;
    }
    else {
        qnode * p = q->front->next;
        strcpy(e, p->str);
        return 1;
    }
}

int empty_q(Queue q) {
    return q->front == q->rear;
}

int Locate_q(Queue q, char *e) {
    qnode *p = q->front->next;
    int i = 0;
    while (p && strcmp(p->str, e) != 0) {
        p = p->next;
        i ++;
    }
    if (p) return i;
    else return -1;
}

void show_q(Queue q) {
    qnode *p = q->front->next;
    int i = 1;
    while (p) {
        printf("%d:%s\n", i, p->str);
        p = p->next;
        i ++;
    }
}

void DestroyQueue(Queue q) {
    qnode *p = q->front, *pt;
    while (p) {
        pt = p;
        p = p->next;
        free(pt->str);
        free(pt);
    }
    free(q);
}
