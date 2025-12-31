// 蓝桥杯 2024 国赛 C/C++ A 组 · E · 最长子段
// 题意：求满足 ∑_{i=L}^R s_i > a(bR − cL) 的子段 [L,R] 的最大长度 R−L+1。
// 做法：前缀和 P[0]=0, P[k]=∑_{1..k} s_i。令 i=L−1, j=R，条件化为
//   P[j] − ab·j > P[i] − ac·i − ac，记 A[j]=P[j]−ab·j，B[i]=P[i]−ac·i，
//   即 B[i] < A[j] + ac。枚举右端点 j，在已插入的 i<j 中找满足 B[i]<A[j]+ac 的最小 i，
// 用离散化 + 树状数组维护前缀最小值下标。
// 复杂度 O(n log n)；n ≤ 3e5，前缀和与乘积用 long long。
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long a, b, c;
    cin >> n >> a >> b >> c;

    vector<long long> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        P[i] = P[i - 1] + x;
    }

    long long ab = a * b, ac = a * c;
    vector<long long> A(n + 1), B(n + 1);
    for (int k = 0; k <= n; ++k) {
        A[k] = P[k] - ab * k;
        B[k] = P[k] - ac * k;
    }

    // 离散化：B 的取值与查询阈值 A[j]+ac
    vector<long long> vals;
    for (int i = 0; i <= n; ++i) vals.push_back(B[i]);
    for (int j = 1; j <= n; ++j) vals.push_back(A[j] + ac);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int N = (int)vals.size();

    auto rankOf = [&](long long x) {
        return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    };

    vector<int> bit(N + 2, INF);
    auto insert = [&](int r, int idx) {
        for (; r <= N; r += r & -r) bit[r] = min(bit[r], idx);
    };
    auto query = [&](int r) {
        int res = INF;
        for (; r > 0; r -= r & -r) res = min(res, bit[r]);
        return res;
    };

    insert(rankOf(B[0]), 0);
    int ans = 0;
    for (int j = 1; j <= n; ++j) {
        long long X = A[j] + ac;
        int cnt = int(lower_bound(vals.begin(), vals.end(), X) - vals.begin()); // B[i] < X 的个数
        int i = query(cnt);
        if (i < INF) ans = max(ans, j - i);
        insert(rankOf(B[j]), j);
    }

    cout << ans << '\n';
    return 0;
}
