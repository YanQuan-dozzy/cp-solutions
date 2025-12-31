// 蓝桥杯 2023 国赛 C/C++ A 组 · E · 第 K 小的和
// 两数组 A、B 两两相加得到 n·m 个和（重复计多次），求第 K 小。
// 排序后二分答案 x：统计和 ≤ x 的二元组个数。双指针 O(n+m) 计数，
// 二分 O(log(值域))，总 O((n+m) log V)，避免堆 O(K·n) 在 n,m≤1e5 时超时。
#include <bits/stdc++.h>
using namespace std;

int n, m;
long long K;
vector<long long> A, B;

// 统计 A[i]+B[j] <= x 的二元组个数
long long countLE(long long x) {
    long long cnt = 0;
    int j = m - 1;
    for (int i = 0; i < n; ++i) {
        while (j >= 0 && B[j] > x - A[i]) --j;
        if (j < 0) break;
        cnt += j + 1;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> K;
    A.resize(n);
    B.resize(m);
    for (auto &x : A) cin >> x;
    for (auto &x : B) cin >> x;
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    long long lo = A[0] + B[0];
    long long hi = A[n - 1] + B[m - 1];
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countLE(mid) >= K) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << "\n";
    return 0;
}
