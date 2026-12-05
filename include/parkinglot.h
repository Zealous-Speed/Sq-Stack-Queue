#ifndef SQ_PARK_H
#define SQ_PARK_H
#include "queue.h"
#include "stack.h"

typedef struct {
    int n, m;
    Stack s;
    Queue q;
} *parking_lot;

parking_lot InitPL();
int entry(parking_lot pl, char *str);
int leave(parking_lot pl, char *str);
int locate(parking_lot pl, char *str);
void show(parking_lot pl, int i);
void destroyPL(parking_lot pl);

#endif //SQ_PARK_H
