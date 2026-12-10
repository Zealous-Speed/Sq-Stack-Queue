#include "parkinglot.h"

#include <stdio.h>
#include <stdlib.h>

parking_lot InitPL() {
    parking_lot pl = (parking_lot) malloc(sizeof(*pl));
    if (!pl)
        return NULL;
    printf("请输入停车场容量和等待队列容量：");
    if (scanf("%d%d", &pl->n, &pl->m) == 2) {
        if (pl->n <= 0 || pl->m < 0) {
            printf("请保证停车场容量为正数，等待队里额容量非负！\n");
            free(pl);
            return NULL;
        }
        pl->s = InitStack(pl->n);
        pl->q = InitQueue(pl->m);
        if (pl->s == NULL || pl->q == NULL) {
            if (pl->s != NULL) DestroyStack(pl->s);
            if (pl->q != NULL) DestroyQueue(pl->q);
            free(pl);
            return NULL;
        }
    }
    else {
        printf("输入错误！\n");
        free(pl);
        return NULL;
    }
    return pl;
}

int entry(parking_lot pl, char *str) {
    if (empty_q(pl->q)) {
        int i = Push(pl->s, str);
        if (i == 1) {
            printf("%s停车成功！\n", str);
            return 1;
        }
        else if (i == -1)
            return -1;
    }
    int j = EnQueue(pl->q, str);
    if (j == 1) {
        printf("%s成功进入等待队列！\n", str);
        return 2;
    } else {
        printf("%s无法进入该停车场！\n", str);
        return 0;
    }
}

int leave(parking_lot pl, char *str) {
    int i = Locate_s(pl->s, str);
    if (i != -1) {
        Stack tmp = InitStack(pl->n);
        char s0[2000];
        int len = pl->s->top - pl->s->list - i;
        for (int j = 0; j < len; j++) {
            Pop(pl->s, s0);
            int t = Push(tmp, s0);
            if (t == -1)
                return -1;
        }
        Pop(tmp, s0);
        printf("%s离开停车场\n", s0);
        int t1 = 1, t2 = 1;
        while (t1 == 1 && !empty_s(tmp)) {
            Pop(tmp, s0);
            t1 = Push(pl->s, s0);
        }
        if (t2 == 1 && !empty_q(pl->q)) {
            DeQueue(pl->q, s0);
            t2 = Push(pl->s, s0);
        }
        DestroyStack(tmp);
        return 1;
    } else {
        printf("%s不在停车场内！\n", str);
        return 0;
    }
}

int locate(parking_lot pl, char *str) {
    int i = Locate_s(pl->s, str);
    int j = Locate_q(pl->q, str);
    if (i != -1) {
        printf("%s 在 %s 的第 %d 个；\n", str, "停车场", i + 1);
        return 1;
    } else if (j != -1) {
        printf("%s 在 %s 的第 %d 个；\n", str, "等待队列", j + 1);
        return 1;
    } else {
        printf("%s不在停车场或等待队列中\n", str);
        return 0;
    }
}

void show(parking_lot pl, int i) {
    switch (i) {
        case 1: {
            printf("停车场：\n");
            show_s(pl->s);
            break;
        }
        case 2: {
            printf("等待队列：\n");
            show_q(pl->q);
            break;
        }
        case 3: {
            printf("停车场：\n");
            show_s(pl->s);
            printf("等待队列：\n");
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
    free(pl);
}
