// 蓝桥杯 2022 国赛 C/C++ C 组 · E · 斐波那契数组
// 题意：最少修改几个元素，使数组满足 a0=a1 且 a_i=a_{i-1}+a_{i-2}（元素为正整数）。
// 做法：合法数列必为 u·F_i（F0=F1=1）。对前 30 项（F31>10^6）统计比值 u=a_i/F_i 出现次数，
//       保留出现最多的一组，其余修改；答案 = n - 最大保留数。复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    vector<long long> fib(n);
    fib[0] = fib[1] = 1;
    for (int i = 2; i < n; ++i) fib[i] = fib[i - 1] + fib[i - 2];

    map<long long, int> freq;
    int best = 0;
    for (int i = 0; i < n && fib[i] <= 1000000; ++i) {
        if (a[i] % fib[i] == 0) {
            long long u = a[i] / fib[i];
            ++freq[u];
            best = max(best, freq[u]);
        }
    }
    cout << n - best << "\n";
    return 0;
}
