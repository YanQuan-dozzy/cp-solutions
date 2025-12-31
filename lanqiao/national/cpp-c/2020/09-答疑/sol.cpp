// 蓝桥杯 2020 国赛 C/C++ C 组 · I · 答疑
// 做法：相邻两人交换的代价比较可知，按 s_i+a_i+e_i 升序排列最优；
//       依次累计进入+答疑时刻即为发消息时刻，累加所有发消息时刻。
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

struct Person { long long s, a, e; };

int main() {
    ios::sync_with_stdio(false);
    int n; cin >> n;
    vector<Person> v(n);
    for (auto& x : v) cin >> x.s >> x.a >> x.e;
    sort(v.begin(), v.end(), [](const Person& x, const Person& y) {
        return x.s + x.a + x.e < y.s + y.a + y.e;
    });
    long long now = 0, ans = 0;
    for (const auto& x : v) {
        now += x.s + x.a;   // 进入并答疑完成，发出消息
        ans += now;
        now += x.e;         // 收拾离开
    }
    cout << ans << "\n";
    return 0;
}
