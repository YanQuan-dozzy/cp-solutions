#include <stdio.h>

int main(void) {
    int n, m, k;
    char x[16];
    if (scanf("%d %15s %d %d", &n, x, &m, &k) != 4) return 0;
    if (n == k) printf("mei you mai %s de\n", x);
    else if (m == k) printf("kan dao le mai %s de\n", x);
    else printf("wang le zhao mai %s de\n", x);
    return 0;
}
