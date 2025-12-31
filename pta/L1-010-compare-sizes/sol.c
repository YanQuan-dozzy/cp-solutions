#include <stdio.h>

int main(void)
{
    int x, y, z, t;
    if (scanf("%d %d %d", &x, &y, &z) != 3)
        return 0;

    if (x > y) { t = x; x = y; y = t; }
    if (x > z) { t = x; x = z; z = t; }
    if (y > z) { t = y; y = z; z = t; }

    printf("%d->%d->%d", x, y, z);
    return 0;
}
