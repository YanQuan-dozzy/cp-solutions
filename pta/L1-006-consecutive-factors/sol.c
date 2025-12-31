#include <stdio.h>
#include <math.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    int x = (int)sqrt((double)n);
    int best = 0, start = 0;
    for (int i = 2; i <= x; i++) {
        int num = 0, sum = n;
        for (int j = i; sum % j == 0 && sum != 0; j++) {
            sum /= j;
            num++;
        }
        if (num > best) {
            best = num;
            start = i;
        }
    }

    if (best == 0) {
        printf("1\n%d", n);
    } else {
        printf("%d\n", best);
        for (int i = start; i < start + best; i++) {
            if (i != start)
                printf("*");
            printf("%d", i);
        }
    }
    return 0;
}
