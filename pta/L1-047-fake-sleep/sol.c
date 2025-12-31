#include <stdio.h>

int main(void) {
    int n, a, b;
    char name[16];
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%15s %d %d", name, &a, &b) != 3) break;
        if (!(a <= 20 && a >= 15) || !(b <= 70 && b >= 50))
            printf("%s\n", name);
    }
    return 0;
}
