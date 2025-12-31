#include <stdio.h>

static int A[100005], B[100005];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int at = 0, bt = 0;   /* 栈顶指针（元素个数） */
    int cnt = 0, maxh = 0;

    for (int i = 0; i < n; ++i) {
        int c;
        scanf("%d", &c);
        if (at == 0 || c < A[at - 1]) {
            A[at++] = c;
        } else if (bt == 0 || c > B[bt - 1]) {
            B[bt++] = c;
        } else {
            if (at > maxh) maxh = at;
            at = 0;
            ++cnt;
            while (bt > 0 && B[bt - 1] > c) A[at++] = B[--bt];
            A[at++] = c;
        }
    }

    if (at > 0) {
        if (at > maxh) maxh = at;
        ++cnt;
        at = 0;
    }
    if (bt > 0) {
        if (bt > maxh) maxh = bt;
        ++cnt;
        bt = 0;
    }

    printf("%d %d", cnt, maxh);
    return 0;
}
