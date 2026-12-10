#include "parkinglot.h"

#include <stdio.h>

int main(void) {
    parking_lot pl = InitPL();
    if (!pl)
        return 0;
    FILE *fp = fopen("data/test.txt", "r");
    char str[2005];
    if (fp) {
        while (fgets(str, 2000, fp)) {
            for (int i = 0; str[i] != '\0'; i++)
                if (str[i] == '\n') {
                    str[i] = '\0';
                    break;
                }
            entry(pl, str);
        }
        fclose(fp);
        printf("\n====================================\n");
        printf("\ntest.txt中的车辆已处理完毕\n");
        printf("\n====================================\n");
    }
    else printf("文件打开失败！\n");
    while (1) {
        int t0;
        printf("\n请选择您接下来要进行的操作：\n");
        printf("1. 新车辆进入停车场；\n");
        printf("2. 指定车辆离开停车场；\n");
        printf("3. 查找某辆车的位置；\n");
        printf("4. 显示停车场、等待队列中的车辆信息；\n");
        printf("请输入：");
        scanf("%d", &t0);
        getchar();
        switch (t0) {
            case 1 : {
                char s[2005];
                printf("请输入您的车牌号：");
                fgets(s, 2000, stdin);
                for (int i = 0; s[i] != '\0'; i++)
                    if (s[i] == '\n') {
                        s[i] = '\0';
                        break;
                    }
                entry(pl, s);
                break;
            }
            case 2 : {
                char s[2005];
                printf("请输入离开的车辆的车牌号：");
                fgets(s, 2000, stdin);
                for (int i = 0; s[i] != '\0'; i++)
                    if (s[i] == '\n') {
                        s[i] = '\0';
                        break;
                    }
                leave(pl, s);
                break;
            }
            case 3 : {
                char s[2005];
                printf("请输入要查询的车辆的车牌号：");
                fgets(s, 2000, stdin);
                for (int i = 0; s[i] != '\0'; i++)
                    if (s[i] == '\n') {
                        s[i] = '\0';
                        break;
                    }
                locate(pl, s);
                break;
            }
            case 4 : {
                int t1;
                printf("请选择显示范围：\n");
                printf("1. 仅显示停车场；\n");
                printf("2. 仅显示等待队列；\n");
                printf("3. 显示停车场和等待队列；\n");
                printf("请输入：\n");
                scanf("%d", &t1);
                getchar();
                while (t1 < 1 || t1 > 3) {
                    printf("请输入1~3之间的数字！\n");
                    printf("请重新输入：");
                    scanf("%d", &t1);
                }
                show(pl, t1);
                break;
            }
            default : {
                printf("请输入1~4之间的数字！\n");
                break;
            }
        }
        printf("\n按r退出，按其他键继续……\n");
        int c = getchar();
        if (c == 'r')
            break;
    }
    destroyPL(pl);
    return 0;
}
