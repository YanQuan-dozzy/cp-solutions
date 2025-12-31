#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, T;
    if (scanf("%d %d", &n, &T) != 2) return 0;
    vector<int> c(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &c[i]);

    stack<int> S[2];                 // 两侧作业堆，交替作为“面前”的堆
    int sn = 0;
    for (int i = n; i >= 1; --i) S[sn].push(i);

    vector<int> ans;
    ans.reserve(n);

    while (!S[0].empty() || !S[1].empty()) {
        while (!S[sn].empty()) {
            int id = S[sn].top(); S[sn].pop();
            if (c[id] > T) S[sn ^ 1].push(id);   // 太乱：叠到另一边
            else ans.push_back(id);              // 合格：批改
        }
        if (!S[sn ^ 1].empty()) {                // 面前空了，另一边还有
            long long sum = 0;
            for (stack<int> t = S[sn ^ 1]; !t.empty(); t.pop())
                sum += c[t.top()];
            T = (int)(sum / (long long)S[sn ^ 1].size());  // 均值向下取整
            sn ^= 1;                             // 换手
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');
}
