#include <stdio.h>

int main(void)
{
    int a, b, c, d;
    if (scanf("%d %d %d %d", &a, &b, &c, &d) != 4) return 0;

    if (c >= a && d >= a) {
        printf("%d-Y %d-Y\n", c, d);
        printf("huan ying ru guan");
    } else if (c >= a && d < a) {
        if (c >= b) {
            printf("%d-Y %d-Y\n", c, d);
            printf("qing 1 zhao gu hao 2");
        } else {
            printf("%d-Y %d-N\n", c, d);
            printf("1: huan ying ru guan");
        }
    } else if (d >= a && c < a) {
        if (d >= b) {
            printf("%d-Y %d-Y\n", c, d);
            printf("qing 2 zhao gu hao 1");
        } else {
            printf("%d-N %d-Y\n", c, d);
            printf("2: huan ying ru guan");
        }
    } else {
        printf("%d-N %d-N\n", c, d);
        printf("zhang da zai lai ba");
    }
    return 0;
}
