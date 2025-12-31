#include <stdio.h>

int main(void)
{
    int a[3][3];
    int sum = 0;

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            if (scanf("%d", &a[i][j]) != 1) return 0;
            sum += a[i][j];
        }

    int missing = 45 - sum;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (a[i][j] == 0) a[i][j] = missing;

    for (int i = 0; i < 3; ++i) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        printf("%d\n", a[x - 1][y - 1]);
    }

    int direction;
    if (scanf("%d", &direction) != 1) return 0;

    int line_sum = 0;
    if (direction >= 1 && direction <= 3) {
        int r = direction - 1;
        for (int c = 0; c < 3; ++c) line_sum += a[r][c];
    } else if (direction >= 4 && direction <= 6) {
        int c = direction - 4;
        for (int r = 0; r < 3; ++r) line_sum += a[r][c];
    } else if (direction == 7) {
        for (int i = 0; i < 3; ++i) line_sum += a[i][i];
    } else {
        for (int i = 0; i < 3; ++i) line_sum += a[i][2 - i];
    }

    static const int prize[25] = {
        0, 0, 0, 0, 0, 0,
        10000, 36, 720, 360, 80, 252, 108, 72, 54, 180, 72, 180, 119,
        36, 306, 1080, 144, 1800, 3600
    };

    printf("%d\n", prize[line_sum]);
    return 0;
}
