#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 100000

static int bit[MAXV + 2];

static void add(int i, int v) {
    for (; i <= MAXV; i += i & -i) bit[i] += v;
}

static int kth(int k) {
    int idx = 0;
    int mask = 1;
    while ((mask << 1) <= MAXV) mask <<= 1;
    for (; mask; mask >>= 1) {
        int nxt = idx + mask;
        if (nxt <= MAXV && bit[nxt] < k) {
            idx = nxt;
            k -= bit[nxt];
        }
    }
    return idx + 1;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *st = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int top = 0;
    char op[16];

    for (int i = 0; i < n; ++i) {
        if (scanf("%15s", op) != 1) break;
        if (op[1] == 'u') {                 /* Push */
            int key;
            scanf("%d", &key);
            st[top++] = key;
            add(key, 1);
        } else if (op[1] == 'o') {          /* Pop */
            if (top == 0) { puts("Invalid"); continue; }
            int key = st[--top];
            add(key, -1);
            printf("%d\n", key);
        } else {                            /* PeekMedian */
            if (top == 0) { puts("Invalid"); continue; }
            int k = (top + 1) / 2;
            printf("%d\n", kth(k));
        }
    }
    return 0;
}
