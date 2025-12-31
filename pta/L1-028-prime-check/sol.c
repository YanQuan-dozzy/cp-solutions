#include <stdio.h>
#include <math.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    for (int i = 0; i < n; i++) {
        int m;
        scanf("%d", &m);
        if (m == 1) {
            puts("No");
        } else {
            int limit = (int)sqrt((double)m);
            int j;
            for (j = 2; j <= limit; j++)
                if (m % j == 0)
                    break;
            if (j > limit)
                puts("Yes");
            else
                puts("No");
        }
    }
    return 0;
}
