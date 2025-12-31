// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · B · 逆序对期望
//
// 题意：1..n 的升序数组，做两次"均匀随机选两个不同位置交换"，求 n=51 时逆序对期望（保留两位小数）。
// 做法：设 T = C(n,2)。交换位置 a<b 时逆序对数的变化为 +-(1 + 2m)，m 是 (a,b) 内取值严格介于
//   两端数之间的元素个数（a 处的数小于 b 处时取 +）。在 T×T 个 (第一次交换, 第二次交换) 上精确枚举求和，
//   除以 T² 即得期望；用 128 位整数保存分母 T²=1625625 的精确分数。
// 复杂度：O(T² · n) ≈ 1275² · 51 ≈ 8.3e7。
// 答案：196/3 = 65.3333…，四舍五入保留两位小数 → 65.33
#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
const int N = 51;

int main() {
    vector<pair<int, int>> sw;
    for (int i = 0; i < N; ++i)
        for (int j = i + 1; j < N; ++j) sw.push_back({i, j});
    long long T = (long long)sw.size();            // 1275
    i128 tot = 0;                                  // 所有 (T1,T2) 的逆序对数之和
    vector<int> a(N);
    for (auto &t1 : sw) {
        iota(a.begin(), a.end(), 0);
        swap(a[t1.first], a[t1.second]);
        long long inv = 0;                         // 第一次交换后的逆序对数
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                if (a[i] > a[j]) ++inv;
        for (auto &t2 : sw) {                      // 逐个模拟第二次交换的增量
            int x = a[t2.first], y = a[t2.second];
            long long m = 0, d;
            if (x < y) {
                for (int c = t2.first + 1; c < t2.second; ++c)
                    if (a[c] > x && a[c] < y) ++m;
                d = 1 + 2 * m;
            } else {
                for (int c = t2.first + 1; c < t2.second; ++c)
                    if (a[c] > y && a[c] < x) ++m;
                d = -(1 + 2 * m);
            }
            tot += (i128)inv + d;
        }
    }
    i128 den = (i128)T * T;
    i128 g = std::__gcd(tot, den);
    long long up = (long long)(tot / g), dn = (long long)(den / g);
    printf("E = %lld/%lld = %.10f\n", up, dn, (double)up / (double)dn);
    printf("answer: %.2f\n", (double)up / (double)dn);
    return 0;
}
