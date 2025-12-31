#include <stdio.h>

int main(void) {
    int R, h, w;
    if (scanf("%d", &R) != 1) return 0;
    for (int i = 0; i < R; i++) {
        if (scanf("%d %d", &h, &w) != 2) break;
        int weight = (int)((h - 100) * 0.9 * 2);
        int d = w - weight;
        if (d < weight * 0.1 && d > -weight * 0.1)
            printf("You are wan mei!\n");
        else if (d >= weight * 0.1)
            printf("You are tai pang le!\n");
        else
            printf("You are tai shou le!\n");
    }
    return 0;
}
