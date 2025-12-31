#include <stdio.h>

static int gender[55];
static char name[55][12];

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    for (int i = 0; i < n; i++)
        scanf("%d %s", &gender[i], name[i]);

    for (int i = 0; i < n / 2; i++) {
        for (int j = n - 1; j > 0; j--) {
            if (gender[i] != gender[j] && gender[j] != 2) {
                printf("%s %s\n", name[i], name[j]);
                gender[j] = 2;
                break;
            }
        }
    }
    return 0;
}
