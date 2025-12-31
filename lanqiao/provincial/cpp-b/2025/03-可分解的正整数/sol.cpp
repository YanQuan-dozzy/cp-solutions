// 蓝桥杯 2025 省赛 C/C++ B 组 · C · 可分解的正整数
// 长为 k、首项为 s 的连续整数和为 k(2s+k-1)/2，要求 k≥3、s 为任意整数。
// 结论：只有 1 不能分解——x≥2 时可取
//   x 为奇数：k=x，s=(3-x)/2，得 [-(x-3)/2 … (x+1)/2]，长度 x≥3；
//   x 为偶数：k=2^(v2(x)+1)，s=(2x/k-k+1)/2，长度 k≥4 且必为整数。
// 故答案即统计 A_i≠1 的个数。
// 复杂度 O(N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    long long ans = 0, x;
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &x);
        if (x != 1) ++ans;
    }
    printf("%lld\n", ans);
    return 0;
}
