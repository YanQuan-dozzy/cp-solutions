/* L2-002 链表去重：按 |data| 拆成保留链与被删除链，数组模拟 */
#include <stdio.h>
#include <stdlib.h>

#define N 100000

static int a[N], b[N], chk[N], rs1[N], rs2[N];

int main(void) {
    int num, n, t, i;
    int l1 = 0, l2 = 0;

    if (scanf("%d %d", &num, &n) != 2) return 0;

    for (i = 0; i < n; i++) {
        scanf("%d", &t);
        scanf(" %d %d", &a[t], &b[t]);
    }

    while (num != -1) {
        int key = abs(a[num]);
        if (!chk[key]) {
            chk[key] = 1;
            rs1[l1++] = num;
        } else {
            rs2[l2++] = num;
        }
        num = b[num];
    }

    if (l1 > 0) {
        for (i = 0; i < l1 - 1; i++) {
            num = rs1[i];
            printf("%05d %d %05d\n", num, a[num], rs1[i + 1]);
        }
        num = rs1[l1 - 1];
        printf("%05d %d -1\n", num, a[num]);
    }

    if (l2 > 0) {
        for (i = 0; i < l2 - 1; i++) {
            num = rs2[i];
            printf("%05d %d %05d\n", num, a[num], rs2[i + 1]);
        }
        num = rs2[l2 - 1];
        printf("%05d %d -1\n", num, a[num]);
    }
    return 0;
}
