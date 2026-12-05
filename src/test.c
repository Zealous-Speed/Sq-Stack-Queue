#include "parkinglot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 测试容量
#define PARK_SIZE 3
#define QUEUE_SIZE 2

int total = 0;
int failed = 0;

// 检查函数返回值
void check(const char *name, int actual, int expected) {
    total++;

    if (actual == expected) {
        printf("[PASS] %s (result = %d)\n", name, actual);
    }
    else {
        failed++;
        printf("[FAIL] %s (expected = %d, actual = %d)\n",
               name, expected, actual);
    }
}

// 创建测试用停车场，不调用带 scanf 的 InitPL()
parking_lot CreateTestPL(void) {
    parking_lot pl = malloc(sizeof(*pl));

    if (!pl)
        return NULL;

    pl->n = PARK_SIZE;
    pl->m = QUEUE_SIZE;

    pl->s = InitStack(pl->n);
    pl->q = InitQueue(pl->m);

    if (!pl->s || !pl->q) {
        free(pl);
        return NULL;
    }

    return pl;
}

// 释放测试数据
void FreeTestPL(parking_lot pl) {
    if (!pl)
        return;

    if (pl->s) {
        for (char **p = pl->s->list; p < pl->s->top; p++)
            free(*p);

        free(pl->s->list);
        free(pl->s);
    }

    if (pl->q) {
        qnode *p = pl->q->front;

        while (p) {
            qnode *next = p->next;
            free(p->str);
            free(p);
            p = next;
        }

        free(pl->q);
    }

    free(pl);
}

// 显示当前状态
void PrintStatus(parking_lot pl, const char *title) {
    printf("\n========== %s ==========\n", title);

    printf("\n[Parking Lot]\n");
    show(pl, 1);

    printf("\n[Waiting Queue]\n");
    show(pl, 2);

    printf("\n==============================\n");
}

int main(void) {
    parking_lot pl = CreateTestPL();

    if (!pl) {
        printf("Initialization failed!\n");
        return 1;
    }

    printf("========== TEST START ==========\n");
    printf("Parking capacity: %d\n", PARK_SIZE);
    printf("Queue capacity: %d\n", QUEUE_SIZE);

    // 1. 测试车辆进入
    printf("\n========== 1. ENTRY TEST ==========\n");

    check("Enter A", entry(pl, "A"), 1);
    check("Enter B", entry(pl, "B"), 1);
    check("Enter C", entry(pl, "C"), 1);

    check("Enter D (waiting)", entry(pl, "D"), 2);
    check("Enter E (waiting)", entry(pl, "E"), 2);

    check("Enter F (full)", entry(pl, "F"), 0);

    PrintStatus(pl, "After Entry");

    // 2. 测试车辆查询
    printf("\n========== 2. LOCATE TEST ==========\n");

    check("Locate A (parking)", locate(pl, "A"), 1);
    check("Locate D (queue)", locate(pl, "D"), 1);
    check("Locate X (not exist)", locate(pl, "X"), 0);

    // 3. 测试中间车辆离场
    printf("\n========== 3. LEAVE MIDDLE CAR ==========\n");

    check("Leave B", leave(pl, "B"), 1);

    PrintStatus(pl, "After B Leaves");

    check("Locate D (promoted)", locate(pl, "D"), 1);
    check("Locate B (removed)", locate(pl, "B"), 0);

    // 4. 测试首辆车离场
    printf("\n========== 4. LEAVE FIRST CAR ==========\n");

    check("Leave A", leave(pl, "A"), 1);

    PrintStatus(pl, "After A Leaves");

    check("Locate E (promoted)", locate(pl, "E"), 1);

    // 5. 测试连续离场
    printf("\n========== 5. CONTINUOUS LEAVE ==========\n");

    check("Leave D", leave(pl, "D"), 1);
    check("Leave C", leave(pl, "C"), 1);
    check("Leave E", leave(pl, "E"), 1);

    PrintStatus(pl, "Empty Parking Lot");

    // 6. 测试异常情况
    printf("\n========== 6. EDGE CASE TEST ==========\n");

    check("Leave from empty parking lot",
          leave(pl, "X"), 0);

    check("Locate in empty parking lot",
          locate(pl, "A"), 0);

    PrintStatus(pl, "Final Status");

    // 7. 测试结果
    printf("\n========== TEST SUMMARY ==========\n");
    printf("Total tests : %d\n", total);
    printf("Passed      : %d\n", total - failed);
    printf("Failed      : %d\n", failed);

    if (failed == 0)
        printf("\nALL TESTS PASSED!\n");
    else
        printf("\nSOME TESTS FAILED!\n");

    FreeTestPL(pl);

    return failed == 0 ? 0 : 1;
}
