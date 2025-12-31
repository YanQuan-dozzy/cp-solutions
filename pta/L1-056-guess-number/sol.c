#include <stdio.h>

#define MAXN 10005

static char name[MAXN][9];
static int cnt[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%8s %d", name[i], &cnt[i]) != 2) return 0;
        sum += cnt[i];
    }

    /* 平均数的一半，整数除法直接截断（全为正数，等价于 C++ 的 sum/n/2） */
    int target = (int)(sum / n / 2);

    int best = cnt[0] - target;
    if (best < 0) best = -best;
    int flag = 0;
    for (int i = 0; i < n; i++) {
        int d = cnt[i] - target;
        if (d < 0) d = -d;
        if (d < best) {
            best = d;
            flag = i;
        }
    }

    printf("%d %s", target, name[flag]);
    return 0;
}
