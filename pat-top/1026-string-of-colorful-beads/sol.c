#include <stdio.h>
#include <string.h>

/* 1026: 滑动窗口求最长「颜色互不相同」段，同长取价值和最大 */

static int val_[100005];
static int a[100005];
static int cnt[100005];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &val_[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);

    memset(cnt, 0, sizeof cnt);
    int bestLen = 0, bestVal = -1, bestL = 0, bestR = 0;
    long long sum = 0;
    int r = 0;
    for (int l = 0; l < n; ++l) {
        while (r < n && cnt[a[r]] == 0) {
            cnt[a[r]] = 1;
            sum += val_[a[r]];
            ++r;
        }
        int len = r - l;
        if (len > bestLen || (len == bestLen && sum > bestVal)) {
            bestLen = len;
            bestVal = (int)sum;
            bestL = l;
            bestR = r - 1;
        }
        cnt[a[l]] = 0;
        sum -= val_[a[l]];
        if (r == l) ++r;
    }

    printf("%d %d %d\n", bestVal, bestL, bestR);
    return 0;
}
