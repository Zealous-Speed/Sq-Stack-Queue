#include "parkinglot.h"

#include <stdio.h>
#include <stdlib.h>

parking_lot InitPL() {
    parking_lot pl = (parking_lot)malloc(sizeof(*pl));
    if (!pl)
        return NULL;
    printf("请输入停车场容量和等待队列容量：");
    scanf("%d%d", &pl->n, &pl->m);
    pl->s = InitStack(pl->n);
    pl->q = InitQueue(pl->m);
    return pl;
}

int entry(parking_lot pl, char *str) {
    if (empty_q(pl->q)) {
        int i = Push(pl->s, str);
        if (i == 1) {
            printf("%s停车成功！\n", str);
            return 1;
        }
    }
    int j = EnQueue(pl->q, str);
    if (j == 1) {
        printf("%s成功进入等待队列！\n", str);
        return 2;
    }
    else {
        printf("%s无法进入该停车场！\n", str);
        return 0;
    }
}

int leave(parking_lot pl, char *str) {
    int i = Locate_s(pl->s, str);
    if (i != -1) {
        Stack tmp = InitStack(pl->n);
        char s0[2000];
        int len = pl->s->top-pl->s->list - i;
        for (int j = 0; j < len; j ++) {
            Pop(pl->s, s0);
            Push(tmp, s0);
        }
        Pop(tmp, s0);
        printf("%s离开停车场\n", s0);
        while (!empty_s(tmp)) {
            Pop(tmp, s0);
            Push(pl->s, s0);
        }
        if (!empty_q(pl->q)) {
            DeQueue(pl->q, s0);
            Push(pl->s, s0);
        }
        DestroyStack(tmp);
        return 1;
    }
    else {
        printf("%s不在停车场内！\n", str);
        return 0;
    }
}

int locate(parking_lot pl, char *str) {
    int i = Locate_s(pl->s, str);
    int j = Locate_q(pl->q, str);
    if (i != -1) {
        printf("%s 在 %s 的第 %d 个；\n", str, "停车场", i+1);
        return 1;
    }
    else if (j != -1) {
        printf("%s 在 %s 的第 %d 个；\n", str, "等待队列", j+1);
        return 1;
    }
    else {
        printf("%s不在停车场或等待队列中\n", str);
        return 0;
    }
}

void show(parking_lot pl, int i) {
    switch (i) {
        case 1: {
            show_s(pl->s);
            break;
        }
        case 2: {
            show_q(pl->q);
            break;
        }
        case 3 : {
            show_s(pl->s);
            show_q(pl->q);
            break;
        }
        default: {
            printf("格式错误！请重新输入：\n");
            break;
        }
    }
}

void destroyPL(parking_lot pl) {
    DestroyStack(pl->s);
    DestroyQueue(pl->q);
    pl->s = NULL;
    pl->q = NULL;
}
