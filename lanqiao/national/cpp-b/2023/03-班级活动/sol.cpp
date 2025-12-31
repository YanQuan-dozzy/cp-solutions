// 蓝桥杯 2023 国赛 C/C++ B 组 · C · 班级活动
// 编程：把同学两两分组，每组 id 相同，求最少修改多少名同学的 id。
// 做法：统计每个 id 出现次数；a=出现 1 次的 id 数，b=Σ max(0, 次数-2)。
//   b>=a 时答案为 b；否则答案为 b+(a-b)/2。复杂度 O(n log n)（map 计数）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<int, int> cnt;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    long long a = 0, b = 0;  // a: 只出现 1 次的 id 数；b: 超量必须修改的人数
    for (auto [id, c] : cnt) {
        if (c == 1) ++a;
        else if (c > 2) b += c - 2;
    }

    long long ans = (b >= a) ? b : b + (a - b) / 2;
    cout << ans << "\n";
    return 0;
}
