#include <stdio.h>

int main(void)
{
    int day;
    if (scanf("%d", &day) != 1)
        return 0;
    if (day < 6)
        printf("%d", day + 2);
    else
        printf("%d", day + 2 - 7);
    return 0;
}
