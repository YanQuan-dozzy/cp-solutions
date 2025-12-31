// 蓝桥杯 2020 国赛 C/C++ B 组 · G · 答疑
// 做法：相邻两人交换比较可知，按 (s_i + a_i + e_i) 升序排列最优；
//       依次累计「进入 + 答疑」时刻即为发消息时刻，累加所有发消息时刻。
// 复杂度：O(n log n)；n ≤ 1000，答案用 long long。
#include <bits/stdc++.h>
using namespace std;

struct Person {
    long long s, a, e;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Person> v(n);
    for (auto &x : v) cin >> x.s >> x.a >> x.e;

    // 排序键：整段占用（进入 + 答疑 + 离开）越短越靠前
    sort(v.begin(), v.end(), [](const Person &x, const Person &y) {
        return x.s + x.a + x.e < y.s + y.a + y.e;
    });

    long long now = 0;   // 当前时刻
    long long ans = 0;   // 发消息时刻之和
    for (const auto &x : v) {
        now += x.s + x.a; // 进入并答疑完成，发出消息
        ans += now;
        now += x.e;       // 收拾东西离开
    }
    cout << ans << "\n";
    return 0;
}
