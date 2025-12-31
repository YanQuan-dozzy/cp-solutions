#include <stdio.h>

int main(void) {
    int a, i = 0;
    while (scanf("%d", &a) == 1) {
        if (a == 250)
            break;
        i++;
    }
    printf("%d\n", i + 1);
    return 0;
}
