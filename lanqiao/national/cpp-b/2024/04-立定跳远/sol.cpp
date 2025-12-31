// 蓝桥杯 2024 国赛 C/C++ B 组 · D · 立定跳远
// 题意：数轴上给定 n 个非递减检查点，可再插入 m 个检查点，并有一次跳跃距离翻倍（2L）的爆发技能，
//       求单次跳跃最远距离 L 的最小值。
// 做法：答案单调，二分 L。检查时对每段距离 d 计算需要的新增检查点 ceil(d/L)-1=(d-1)/L；
//       爆发技能等价于多一个“跳板”额度，故总预算为 m+1，所需点数 ≤ m+1 即可行。
// 复杂度：二分 O(log a_n)，每次检查 O(n)；n≤1e5，a_i≤1e8。
#include <bits/stdc++.h>
using namespace std;

int n;
long long m;
vector<long long> a;

bool check(long long L) {
    long long need = 0;
    long long prev = 0;
    for (int i = 0; i < n; ++i) {
        long long d = a[i] - prev;
        need += (d - 1) / L;  // ceil(d/L)-1
        prev = a[i];
    }
    return need <= m + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    a.resize(n);
    for (auto &x : a) cin >> x;

    long long lo = 1, hi = a.back();
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << "\n";
    return 0;
}
