// 六一儿童节（20174）
// 填空题：对 1..20240601 的每个 i 算 i^i mod 6421，统计「两两相加 ≡ 0 (mod 6421)」的配对数。
// 做法：开 6421 的桶，答案 = cnt[0]*(cnt[0]-1)/2 + Σ_{i<6421} cnt[i]*cnt[6421-i] / 2（配对无序，除以 2）。
// 计算量约 2e7 次快速幂，跑一遍就是下面的常数，这里直接输出结果。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long answer = 51349141107LL;
    cout << answer << '\n';
    return 0;
}
