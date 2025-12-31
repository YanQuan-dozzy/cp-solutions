// 蓝桥杯 2024 国赛 C/C++ C 组 · G · 特别的数组
// 题意：删除一段连续子数组后，剩下的前缀与后缀所有元素互不相同，求剩余最大长度。
// 做法：先求最长去重前缀 lp、最长去重后缀 rp；后缀内部必然互不相同。
//       枚举前缀长度 i，前缀新加入的值若在后缀出现，则从后缀可用长度中扣除对应次数。
// 复杂度 O(n) 期望（哈希表）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 最长前缀 1..lp 互不相同
    unordered_set<int> seen;
    int lp = 0;
    for (int i = 1; i <= n; ++i) {
        if (seen.count(a[i])) break;
        seen.insert(a[i]);
        lp = i;
    }

    // 最长后缀 rp..n 互不相同
    seen.clear();
    int rp = n + 1;
    for (int i = n; i >= 1; --i) {
        if (seen.count(a[i])) break;
        seen.insert(a[i]);
        rp = i;
    }

    unordered_map<int, int> freqSuf;
    for (int i = rp; i <= n; ++i) ++freqSuf[a[i]];

    int sufEligible = n - rp + 1;  // 后缀中尚未与前缀冲突的元素数
    unordered_set<int> inPre;
    int ans = 0;

    for (int i = 0; i <= lp; ++i) {
        if (i > 0) {
            inPre.insert(a[i]);
            auto it = freqSuf.find(a[i]);
            if (it != freqSuf.end()) sufEligible -= it->second;
        }
        ans = max(ans, i + sufEligible);
    }

    cout << ans << "\n";
    return 0;
}
