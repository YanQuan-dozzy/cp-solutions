// 蓝桥杯 2026 省赛 C/C++ A 组 · D · 切割木材
// 组别：C/C++ A 组
// 洛谷 P16227  https://www.luogu.com.cn/problem/P16227
// 题意：给定 N 根木材长度 A_i，最多 K 次切割（每次把一段切成两段正整数长），
//       使所有木段长度 <= L，求最小可行的 L。
// 做法：二分 L。长度为 a 的木材要切成每段 <= L，最少切成 ceil(a / L) 段，即需 ceil(a/L) - 1 = (a-1)/L 刀。
//       判定 sum((A_i - 1) / L) <= K 即可。L 越大所需刀数越少，单调。
// 复杂度：O(N log maxA)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static char buf[1 << 25];
int bufLen = 0, bufPos = 0;

inline int gc() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}

inline ll readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = (int)readInt();
    ll k = readInt();
    vector<int> a(n);
    int mx = 0;
    for (int i = 0; i < n; ++i) {
        a[i] = (int)readInt();
        if (a[i] > mx) mx = a[i];
    }

    // 判定：所有木材按长度 L 切，总刀数是否 <= K
    auto ok = [&](int L) {
        ll cuts = 0;
        for (int i = 0; i < n; ++i) {
            cuts += (ll)(a[i] - 1) / L;
            if (cuts > k) return false;      // 提前退出，避免溢出/多算
        }
        return cuts <= k;
    };

    int lo = 1, hi = mx;                     // hi 一定可行（不需要切割）
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
