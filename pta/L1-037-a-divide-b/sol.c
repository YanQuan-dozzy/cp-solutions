#include <stdio.h>

int main(void) {
    int a, b;
    float x;
    if (scanf("%d%d", &a, &b) != 2) return 0;
    if (b == 0) {
        printf("%d/%d=Error", a, b);
        return 0;
    }
    x = (float)(1.0 * a / b);
    if (b < 0)
        printf("%d/(%d)=%.2f", a, b, x);
    else
        printf("%d/%d=%.2f", a, b, x);
    return 0;
}
