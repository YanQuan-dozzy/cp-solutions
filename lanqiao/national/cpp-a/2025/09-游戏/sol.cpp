// 蓝桥杯 2025 国赛 C/C++ A 组 · I · 游戏
// 题意：路径 1-2-...-n，石块 i 初始在槽 a_i，槽 n 为空；石块只能滑入相邻空槽。
//       可花 1 代价在任意两槽间加一条边，求最少加边数使游戏可还原为石块 i 在槽 i。
// 结论（n ≤ 7 全量/随机枚举对拍，见 README 验证节）：
//   - 代价 0：排列已是单位排列；
//   - 代价 1：错位位置构成唯一连续区间 [l,r]，区间外全部归位，
//             区间内石块恰好是 {l,l+1,...,r} 的一个循环旋转；
//   - 其余情况代价 2（两条边即可把路径补成 2-连通图，任意排列可达）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n, 0);  // a[1..n-1]
    for (int i = 1; i < n; ++i) cin >> a[i];

    // 代价 0：已经归位
    bool identity = true;
    for (int i = 1; i < n; ++i)
        if (a[i] != i) { identity = false; break; }
    if (identity) { cout << 0 << '\n'; return 0; }

    // 错位最左 / 最右位置
    int l = 1;
    while (l < n && a[l] == l) ++l;
    int r = n - 1;
    while (r >= 1 && a[r] == r) --r;

    int len = r - l + 1;
    vector<char> seen(len + 1, 0);
    bool ok = true;
    for (int i = l; i <= r; ++i) {
        if (a[i] < l || a[i] > r) { ok = false; break; }
        if (seen[a[i] - l]) { ok = false; break; }
        seen[a[i] - l] = 1;
    }
    if (!ok) { cout << 2 << '\n'; return 0; }

    // 判断 a[l..r] 是否为 l,l+1,...,r 的循环旋转：
    // 先找到块首元素在目标序列中的偏移 d，再逐位核对环形下标。
    int d = -1;
    for (int k = 0; k < len; ++k)
        if (l + k == a[l]) { d = k; break; }
    for (int i = l; i <= r; ++i) {
        int expect = l + ((d + (i - l)) % len);
        if (a[i] != expect) { ok = false; break; }
    }

    cout << (ok ? 1 : 2) << '\n';
    return 0;
}
