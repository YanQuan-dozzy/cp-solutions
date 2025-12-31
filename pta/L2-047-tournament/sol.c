#include <stdio.h>
#include <stdlib.h>

/* k <= 18，n = 2^k <= 262144，数组长度 2n，放全局避免爆栈 */
static int lose[1 << 20];
static int mx[1 << 20];
static int win[1 << 20];

int main(void) {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    int n = 1 << k;

    for (int i = 1; i <= k; ++i) {
        int cnt = 1 << (k - i);
        int start = cnt;
        for (int j = 0; j < cnt; ++j) scanf("%d", &lose[start + j]);
    }

    int w;
    scanf("%d", &w);

    for (int v = n - 1; v >= 1; --v) {
        int m = lose[v];
        if (mx[2 * v] > m) m = mx[2 * v];
        if (mx[2 * v + 1] > m) m = mx[2 * v + 1];
        mx[v] = m;
    }

    int ok = 1;
    win[1] = w;

    for (int v = 1; v < n && ok; ++v) {
        int W = win[v], L = lose[v];

        if (W < L || mx[v] > W) {
            ok = 0;
            break;
        }

        if (W == L) {
            win[2 * v] = win[2 * v + 1] = W;
        } else {
            int leftCanBeLow = (mx[2 * v] <= L);
            int rightCanBeLow = (mx[2 * v + 1] <= L);

            if (leftCanBeLow) {
                win[2 * v] = L;
                win[2 * v + 1] = W;
            } else if (rightCanBeLow) {
                win[2 * v] = W;
                win[2 * v + 1] = L;
            } else {
                ok = 0;
            }
        }
    }

    if (!ok) {
        printf("No Solution\n");
        return 0;
    }

    for (int i = n; i < 2 * n; ++i) {
        if (i > n) putchar(' ');
        printf("%d", win[i]);
    }
    putchar('\n');
    return 0;
}
