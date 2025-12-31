#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    int init[6];
    for (int i = 0; i < 6; ++i)
        if (scanf("%d", &init[i]) != 1) return 0;

    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < 6; ++i) {
        bool used[7] = {false};
        used[init[i]] = true;

        int result = 0;
        for (int k = 0; k < n; ++k) {
            for (int point = 6; point >= 1; --point) {
                if (!used[point]) {
                    used[point] = true;
                    result = point;
                    break;
                }
            }
        }

        if (i > 0) putchar(' ');
        printf("%d", result);
    }

    putchar('\n');
    return 0;
}
