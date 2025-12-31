#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        int gender, height, weight;
        if (scanf("%d %d %d", &gender, &height, &weight) != 3) return 0;
        if (gender == 1) {
            if (height > 130)
                printf("ni li hai! ");
            else if (height == 130)
                printf("wan mei! ");
            else
                printf("duo chi yu! ");
            if (weight > 27)
                printf("shao chi rou!\n");
            else if (weight == 27)
                printf("wan mei!\n");
            else
                printf("duo chi rou!\n");
        } else {
            if (height > 129)
                printf("ni li hai! ");
            else if (height == 129)
                printf("wan mei! ");
            else
                printf("duo chi yu! ");
            if (weight > 25)
                printf("shao chi rou!\n");
            else if (weight == 25)
                printf("wan mei!\n");
            else
                printf("duo chi rou!\n");
        }
    }
    return 0;
}
