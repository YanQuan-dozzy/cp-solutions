#include <bits/stdc++.h>
using namespace std;

// 最长「所有颜色互不相同」的连续段；长度相同时取总价值最大的一段
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &val[i]);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);

    vector<int> cnt(n + 1, 0);
    int bestLen = 0, bestVal = -1, bestL = 0, bestR = 0;
    long long sum = 0;
    int r = 0;
    for (int l = 0; l < n; ++l) {
        while (r < n && cnt[a[r]] == 0) {
            cnt[a[r]] = 1;
            sum += val[a[r]];
            ++r;
        }
        int len = r - l;
        if (len > bestLen || (len == bestLen && sum > bestVal)) {
            bestLen = len;
            bestVal = (int)sum;
            bestL = l;
            bestR = r - 1;
        }
        // 左指针前移，弹出 a[l]
        cnt[a[l]] = 0;
        sum -= val[a[l]];
        if (r == l) ++r;      // 空窗口时保持 r 不落后
    }

    printf("%d %d %d\n", bestVal, bestL, bestR);
    return 0;
}
