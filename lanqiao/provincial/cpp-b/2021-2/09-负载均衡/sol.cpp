// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · I · 负载均衡
//
// 题意：n 台计算机各有算力 v_i；m 个任务按时间给出 (a, b, c, d)，在第 a 秒往 b 号机派发
//   耗时 c 秒、占用 d 算力的任务。分配前先释放所有已结束（结束时刻 <= a）的任务；
//   剩余算力不足则输出 -1 并丢弃，否则占用并输出剩余算力。
// 做法：每台机开一个小根堆，按"结束时刻"存 (结束时刻, 占用算力)，维护当前已用算力 used[b]。
//   任务时刻 a 单调不减，故每个任务只会被弹出一次，总复杂度 O((n + m) log m)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<long long> v(n + 1), used(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &v[i]);

    // 每台机一个按结束时刻排序的小根堆
    vector<priority_queue<pair<long long, long long>,
                           vector<pair<long long, long long>>,
                           greater<pair<long long, long long>>>>
        pq(n + 1);

    while (m--) {
        long long a, d;
        int b, c;
        scanf("%lld %d %d %lld", &a, &b, &c, &d);
        while (!pq[b].empty() && pq[b].top().first <= a) {  // 结束时刻 <= a 的都已释放
            used[b] -= pq[b].top().second;
            pq[b].pop();
        }
        if (v[b] - used[b] < d) {
            puts("-1");
        } else {
            used[b] += d;
            pq[b].push({a + c, d});
            printf("%lld\n", v[b] - used[b]);
        }
    }
    return 0;
}
