#include <stdio.h>

/* N <= 1e3，全部用全局数组，避免栈上大数组 */
static int a[100005];
static int box[100005];      /* 小盒子：数组栈 */
static int flat[100005];     /* 所有松枝按顺序摊平存放 */
static int bstart[100005];   /* 每根松枝在 flat 中的起点 */
static int blen[100005];     /* 每根松枝的长度 */

int main(void) {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);

    int pos = 0, bt = 0;   /* bt：小盒子栈顶（元素个数） */
    int bl = 0, fl = 0, nb = 0;

    for (;;) {
        if (bl == 0) {
            if (bt > 0) {
                flat[fl + bl++] = box[--bt];
            } else if (pos < N) {
                flat[fl + bl++] = a[pos++];
            } else {
                break;
            }
        } else {
            int last = flat[fl + bl - 1];
            int inserted = 0, endBranch = 0;

            if (bt > 0 && box[bt - 1] <= last) {
                flat[fl + bl++] = box[--bt];
                inserted = 1;
            } else {
                if (pos < N) {
                    int x = a[pos];
                    if (x <= last) {
                        flat[fl + bl++] = x;
                        ++pos;
                        inserted = 1;
                    } else if (bt < M) {
                        box[bt++] = x;
                        ++pos;
                    } else {
                        endBranch = 1;
                    }
                } else {
                    endBranch = 1;
                }
            }

            if (inserted && bl == K) endBranch = 1;
            if (endBranch) {
                bstart[nb] = fl;
                blen[nb] = bl;
                ++nb;
                fl += bl;
                bl = 0;
            }
        }
    }

    for (int i = 0; i < nb; ++i) {
        for (int j = 0; j < blen[i]; ++j) {
            if (j) putchar(' ');
            printf("%d", flat[bstart[i] + j]);
        }
        putchar('\n');
    }
    return 0;
}
