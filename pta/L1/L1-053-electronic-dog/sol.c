#include <stdio.h>

int main(void) {
    int a, b;
    if (scanf("%d%d", &a, &b) != 2) return 0;
    a = a + b;
    for (b = 0; b < a; b++)
        printf("Wang!");
    printf("\n");
    return 0;
}
