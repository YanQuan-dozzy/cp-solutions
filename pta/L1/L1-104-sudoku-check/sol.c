#include <stdio.h>
#include <string.h>

static int mp[10][10];
static int a[10], b[10];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int z = 1; z <= n; z++) {
        int isLegal = 0;

        int badval = 0;
        for (int i = 1; i <= 9; i++)
            for (int j = 1; j <= 9; j++) {
                scanf("%d", &mp[i][j]);
                if (mp[i][j] < 1 || mp[i][j] > 9) badval = 1;
            }
        if (badval) {          /* 出现 1~9 之外的数字，必然不是合法数独 */
            puts("0");
            continue;
        }

        /* 每行、每列必须 1~9 各出现一次 */
        for (int i = 1; i <= 9; i++) {
            isLegal = 0;
            memset(a, 0, sizeof(a));
            memset(b, 0, sizeof(b));

            for (int j = 1; j <= 9; j++) {
                a[mp[i][j]]++;
                b[mp[j][i]]++;
            }

            for (int k = 1; k <= 9; k++) {
                if (a[k] == 0 || b[k] == 0 || a[k] > 1 || b[k] > 1) {
                    isLegal = 1;
                    break;
                }
            }
            if (isLegal == 1) break;
        }

        /* 每个 3x3 宫格必须 1~9 各出现一次 */
        int isLegalBox = 0;
        for (int x = 1; x <= 7; x += 3) {
            for (int y = 1; y <= 7; y += 3) {
                memset(a, 0, sizeof(a));
                for (int i = x; i < x + 3; i++)
                    for (int j = y; j < y + 3; j++)
                        a[mp[i][j]]++;

                for (int k = 1; k <= 9; k++) {
                    if (a[k] == 0 || a[k] > 1) {
                        isLegalBox = 1;
                        break;
                    }
                }
                if (isLegalBox == 1) break;
            }
        }

        puts((isLegal == 1 || isLegalBox == 1) ? "0" : "1");
    }
    return 0;
}
