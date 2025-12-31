#include <stdio.h>

int main(void) {
    int n;
    char c;
    float height;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf(" %c %f", &c, &height) != 2) break;
        if (c == 'M')
            printf("%.2f\n", height / 1.09);
        else
            printf("%.2f\n", height * 1.09);
    }
    return 0;
}
