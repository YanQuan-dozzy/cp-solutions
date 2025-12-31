#include <stdio.h>

static int used[1000000];   /* 4 MB：放全局，避开 1 MB 栈 */

int main(void)
{
    int m;
    if (scanf("%d", &m) != 1)
        return 0;

    for (int i = 0; i < m; i++) {
        int n;
        scanf("%d", &n);
        for (int j = 0; j < n; j++) {
            int id;
            scanf("%d", &id);
            if (n != 1)
                used[id] = 1;
        }
    }

    int q, printed = 0;
    scanf("%d", &q);
    for (int i = 0; i < q; i++) {
        int id;
        scanf("%d", &id);
        if (used[id] == 0) {
            if (printed)
                putchar(' ');
            printf("%05d", id);
            used[id] = 1;
            printed++;
        }
    }
    if (printed == 0)
        printf("No one is handsome");
    return 0;
}
