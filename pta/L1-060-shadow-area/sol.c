#include <stdio.h>

int main(void) {
    int x, y;
    if (scanf("%d%d", &x, &y) != 2) return 0;
    int S = (100 * 100 - 100 * y - 100 * (100 - x)) / 2;
    printf("%d", S);
    return 0;
}
