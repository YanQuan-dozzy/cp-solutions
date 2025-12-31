#include <stdio.h>

int main(void)
{
    float t, s, a;
    if (scanf("%f%f", &t, &s) != 2) return 0;
    a = t / (s * s);
    printf("%.1f\n", a);
    if (a > 25)
        printf("PANG");
    else
        printf("Hai Xing");
    return 0;
}
