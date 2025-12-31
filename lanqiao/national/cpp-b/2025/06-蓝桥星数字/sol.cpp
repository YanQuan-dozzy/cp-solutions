// 蓝桥杯 2025 国赛 C/C++ B 组 · F · 蓝桥星数字
// 题意：相邻数位奇偶交替的数从 10 起递增排列，求第 N 个（N ≤ 1e12）。
// 做法：数位 DP 统计 ≤ x 的合法数个数（短位数直接按 9·5^(L-1) 计数，等长位贴界搜索，
//       带记忆化），再二分查找第 N 个。
// 复杂度：O(log^2 值域)。
#include <bits/stdc++.h>
using namespace std;

string s;
int n;
long long memo[20][2][2];
bool seen[20][2][2];

long long dfs(int pos, int prevOdd, bool tight) {
    if (pos == n) return 1;
    if (seen[pos][prevOdd][tight]) return memo[pos][prevOdd][tight];
    seen[pos][prevOdd][tight] = true;
    int limit = tight ? (s[pos] - '0') : 9;
    long long res = 0;
    int lo = (pos == 0) ? 1 : 0;
    for (int d = lo; d <= limit; ++d) {
        if (pos != 0 && (d & 1) == prevOdd) continue;
        res += dfs(pos + 1, d & 1, tight && d == limit);
    }
    return memo[pos][prevOdd][tight] = res;
}

// 统计 [10, x] 中相邻数位奇偶交替的数个数
long long countLe(long long x) {
    if (x < 10) return 0;
    s = to_string(x);
    n = s.size();
    long long total = 0;
    for (int L = 2; L < n; ++L) {
        long long c = 9;
        for (int t = 2; t <= L; ++t) c *= 5;
        total += c;
    }
    memset(seen, false, sizeof(seen));
    total += dfs(0, 0, true);
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    cin >> N;
    long long lo = 10, hi = 1000000000000000000LL;  // 1e18 上界足够
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (countLe(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << "\n";
    return 0;
}
