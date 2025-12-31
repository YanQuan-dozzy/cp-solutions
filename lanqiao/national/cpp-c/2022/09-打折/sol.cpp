// 蓝桥杯 2022 国赛 C/C++ C 组 · I · 打折
// 题意：只能选一天采购全部 n 种物品，店铺在 [s_i,t_i] 按折扣率 p_i 打折，求最小花费。
// 做法：每种物品用 multiset 维护可选价格（原价常驻）。事件在 s_i 加入折后价、t_i+1 移除；
//       按天扫描事件，更新全局总价并取最小值。复杂度 O(Σc_i log n)。
#include <bits/stdc++.h>
using namespace std;

struct Ev { long long day; int item; long long price; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<multiset<long long>> ms(n + 1);
    vector<Ev> ev;

    for (int i = 0; i < m; ++i) {
        long long s, t, p, c;
        cin >> s >> t >> p >> c;
        for (int j = 0; j < c; ++j) {
            int a; long long b;
            cin >> a >> b;
            ms[a].insert(b);  // 原价常驻，未打折时按原价买
            long long pb = p * b / 100;
            ev.push_back({s, a, pb});
            ev.push_back({t + 1, a, -pb - 1});  // 负数表示移除该折后价
        }
    }

    long long sum = 0;
    for (int i = 1; i <= n; ++i) sum += *ms[i].begin();
    sort(ev.begin(), ev.end(), [](const Ev &x, const Ev &y) { return x.day < y.day; });

    long long ans = sum;
    int i = 0, E = (int)ev.size();
    while (i < E) {
        long long day = ev[i].day;
        while (i < E && ev[i].day == day) {
            int a = ev[i].item;
            long long pr = ev[i].price;
            sum -= *ms[a].begin();
            if (pr < 0) ms[a].erase(ms[a].find(-1 - pr));
            else ms[a].insert(pr);
            sum += *ms[a].begin();
            ++i;
        }
        ans = min(ans, sum);
    }
    cout << ans << "\n";
    return 0;
}
