// 蓝桥杯 2024 国赛 C/C++ C 组 · G · 特别的数组（题号 20149）
// 题意：选择一段连续子数组移除，剩余 = 前缀 a[0..i-1] + 后缀 a[s..n-1]，
//       要求两部分内部互不相同、且相互之间也没有重复值；求剩余元素最大长度。
// 算法（双指针 + 末次出现位置）：
//   1. lp：最长内部去重前缀的长度；rp0：最长内部去重后缀的起点（0 下标）。
//      任何合法前缀长度 i ≤ lp，任何合法后缀起点 s ≥ rp0。
//   2. 枚举前缀长度 i（0..lp），维护已出现于前缀的值集合；
//      lastBad 记录后缀区域中与前缀冲突的最靠右位置，后缀起点必须在它之后。
//      随前缀变长，冲突位置只会右移，因此整体 O(n)。
// 复杂度：时间 O(n)，空间 O(max a_i)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // 最长去重前缀长度 lp
    vector<char> seen(100001, 0);
    int lp = 0;
    for (int i = 0; i < n; ++i) {
        if (seen[a[i]]) break;
        seen[a[i]] = 1;
        lp = i + 1;
    }

    // 最长去重后缀起点 rp0（0 下标）
    seen.assign(100001, 0);
    int rp0 = n;
    for (int i = n - 1; i >= 0; --i) {
        if (seen[a[i]]) break;
        seen[a[i]] = 1;
        rp0 = i;
    }

    // 每个值在原数组中最后一次出现的位置（0 下标）
    vector<int> last(100001, -1);
    for (int i = 0; i < n; ++i) last[a[i]] = i;

    vector<char> inPre(100001, 0);
    int lastBad = rp0 - 1;   // 后缀区域中与前缀冲突的最靠右位置
    int ans = 0;

    for (int i = 0; i <= lp; ++i) {
        if (i > 0) {
            int v = a[i - 1];
            inPre[v] = 1;
            lastBad = max(lastBad, last[v]);
        }
        // 后缀起点必须越过所有冲突位置；前缀与后缀不得重叠（s < i 时补到 i）
        int s = max(rp0, lastBad + 1);
        if (s < i) s = i;
        ans = max(ans, i + n - s);
    }

    cout << ans << '\n';
    return 0;
}
