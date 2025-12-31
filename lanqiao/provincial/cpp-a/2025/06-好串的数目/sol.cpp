// 蓝桥杯 2025 省赛 C/C++ A 组 · F · 好串的数目
// 题意：数字串中，长度为 1 的子串都是好串；长度 >1 的子串若能拆成两个「连续非递减子串」
//       （相邻两位相等或 +1）则也是好串。求好子串个数，n <= 1e5。
// 做法：把 s[i] -> s[i+1] 中「既不相等也不 +1」的位置记为断点。子串能拆成两段连续非递减串
//       <=> 子串内部断点数不超过 1（0 个断点随便拆；恰 1 个断点就只能在断点处拆）。
//       于是对每个左端点 l，找出「>= l 的第二个断点」b2，则 r 取值范围 [l, min(n-1, b2)]。
//       断点表单调，双指针即可 O(n)。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    vector<int> brk;                       // 断点：brk 中 i 表示 s[i] 与 s[i+1] 之间断开
    for (int i = 0; i + 1 < n; ++i)
        if (!(s[i + 1] == s[i] || s[i + 1] == s[i] + 1)) brk.push_back(i);

    long long ans = 0;
    int idx = 0;                           // 第一个 >= l 的断点在 brk 中的下标
    for (int l = 0; l < n; ++l) {
        while (idx < (int)brk.size() && brk[idx] < l) ++idx;
        int b2 = (idx + 1 < (int)brk.size()) ? brk[idx + 1] : n;
        int hi = min(n - 1, b2);
        ans += (long long)(hi - l + 1);
    }
    printf("%lld\n", ans);
    return 0;
}
