// 蓝桥杯 2026 省赛 研究生组 · U · 双人成行
//
// 题意：N×M 网格，两人各选一个不同格子，按同一操作序列同时移动（越界则原地不动）。求有多少
//       有序初始位置对最终落在同一格。
// 做法：横向移动只改列、纵向移动只改行，行与列独立。
//       一维上 f(x) = clamp(x + s, lo, hi) 这一族在复合下封闭：
//         'U'（x -> max(x-1,1)）：s -= 1，lo = max(lo-1,1)，hi = max(hi-1,1)
//         'D'（x -> min(x+1,N)）：s += 1，lo = min(lo+1,N)，hi = min(hi+1,N)
//       于是扫一遍序列就得到最终的 f。统计每个终点被多少起点映射到：
//       有序点对数 = Σ f_row(r) 相同 = (Σ cntRow^2)(Σ cntCol^2)，再减去两人同起点的情况 N*M。
// 复杂度：O(|S| + N + M)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 一维：N 个位置，按序列求出 f(x) = clamp(x + s, lo, hi)，返回 Σ (终点计数)^2
static ll solve1D(int N, const string& S, char neg, char pos) {
    ll s = 0, lo = 1, hi = N;
    for (char c : S) {
        if (c == neg) {              // 向 1 方向走，夹到 1
            --s;
            if (lo > 1) --lo;
            if (hi > 1) --hi;
        } else if (c == pos) {       // 向 N 方向走，夹到 N
            ++s;
            if (lo < N) ++lo;
            if (hi < N) ++hi;
        }
    }
    vector<ll> cnt(N + 2, 0);
    for (int x = 1; x <= N; ++x) {
        ll y = x + s;
        if (y < lo) y = lo;
        if (y > hi) y = hi;
        ++cnt[(size_t)y];
    }
    ll sum = 0;
    for (int y = 1; y <= N; ++y) sum += cnt[y] * cnt[y];
    return sum;
}

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    static char buf[1000005];
    scanf("%s", buf);
    string S(buf);
    ll row = solve1D(N, S, 'U', 'D');
    ll col = solve1D(M, S, 'L', 'R');
    printf("%lld\n", row * col - 1LL * N * M);
    return 0;
}
