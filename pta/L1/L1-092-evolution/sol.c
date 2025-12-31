#include <stdio.h>

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        if (a * b == c) printf("Lv Yan\n");
        else if (a + b == c) printf("Tu Dou\n");
        else printf("zhe du shi sha ya!\n");
    }
    return 0;
}
