// 蓝桥杯 2023 省赛 C/C++ B 组 H · 整数删除
//
// 题意：重复 K 次「删掉最小的数（相同取最靠前的），把它的值加到左右相邻的数上」，输出剩下的序列。
// 做法：双向链表维护当前序列 + 小根堆（值, 原下标）取最小值，堆中懒删除（值已变化的旧记录直接丢弃）。
//   每次删除后只更新左右两个邻居并把它们重新入堆。每条元素入堆次数 O(1) 摊销外的更新很少，
//   复杂度 O((N + K) log N)。注意累加后数值可能超过 int，用 long long。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
long long a[MAXN];
int L[MAXN], R[MAXN];
bool alive[MAXN];

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        L[i] = i - 1;
        R[i] = i + 1;
        alive[i] = true;
        pq.push({a[i], i});
    }
    R[n - 1] = -1;
    while (k--) {
        while (!pq.empty() && (!alive[pq.top().second] || pq.top().first != a[pq.top().second]))
            pq.pop();                      // 懒删除失效记录
        auto [v, i] = pq.top();
        pq.pop();
        alive[i] = false;
        int li = L[i], ri = R[i];
        if (li != -1) {
            a[li] += v;
            pq.push({a[li], li});
            R[li] = ri;
        }
        if (ri != -1) {
            a[ri] += v;
            pq.push({a[ri], ri});
            L[ri] = li;
        }
    }
    bool first = true;
    for (int i = 0; i < n; ++i) {
        if (!alive[i]) continue;
        if (!first) putchar(' ');
        first = false;
        printf("%lld", a[i]);
    }
    putchar('\n');
    return 0;
}
