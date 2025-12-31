#include <stdio.h>

int main(void)
{
    float bz1, sx, bz2, jx;
    if (scanf("%f %f %f", &bz1, &sx, &bz2) != 3) return 0;
    if (sx == 0)
        sx = 2.455f;
    else
        sx = 1.26f;
    jx = bz1 * sx;
    printf("%.2f ", jx);
    if (jx < bz2)
        printf("^_^");
    else
        printf("T_T");
    return 0;
}
