#include "parkinglot.h"

#include <stdio.h>

int main(void) {
    parking_lot pl = InitPL();
    FILE *fp = fopen("data/test.txt", "r");
    char str[2000];
    while (fgets(str, 2000, fp)) {
        for (int i = 0; str[i] != '\0'; i ++)
            if (str[i] == '\n') {
                str[i] = '\0';
                break;
            }
        entry(pl, str);
    }
    scanf("%s", str);
    leave(pl, str);
    show(pl, 3);
    destroyPL(pl);
    return 0;
}