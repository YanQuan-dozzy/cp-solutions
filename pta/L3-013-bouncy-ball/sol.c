#include <stdio.h>

int main(void) {
    int w, p;
    if (scanf("%d %d", &w, &p) != 2) return 0;
    double ans = 20000000.0 / (9.8 * w * p);
    printf("%.3f\n", ans);
    return 0;
}
