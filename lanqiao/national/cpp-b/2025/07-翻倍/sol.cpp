// 蓝桥杯 2025 国赛 C/C++ B 组 · G · 翻倍
// 题意：每次可把任意一个数翻倍，求序列变为不降序列的最少操作次数。
// 做法：从左到右贪心。前一项固定，当前项翻倍到首次不小于前一项即可；多翻只会抬高
//       后面的门槛，不会更优。用 __int128 承载翻倍过程，避免 2^32 级数据溢出。
// 复杂度：O(n log 值域)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<unsigned long long> a(n);
    for (auto &x : a) cin >> x;

    long long ans = 0;
    __int128 prev = a[0];
    for (int i = 1; i < n; ++i) {
        __int128 cur = a[i];
        int cnt = 0;
        while (cur < prev) {
            cur *= 2;
            ++cnt;
        }
        ans += cnt;
        prev = cur;
    }
    cout << ans << "\n";
    return 0;
}
