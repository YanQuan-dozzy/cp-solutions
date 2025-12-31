#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> c(n);
    for (int i = 0; i < n; ++i) scanf("%d", &c[i]);

    // 第一行：所有最高分组合的编号，升序
    int mx = *max_element(c.begin(), c.end());
    bool first = true;
    for (int i = 0; i < n; ++i)
        if (c[i] == mx) {
            if (!first) putchar(' ');
            printf("%d", i + 1);
            first = false;
        }
    putchar('\n');

    // 按 (得分, 编号) 升序排，二分才有“最小得分 + 最小编号”的语义
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        return c[a] != c[b] ? c[a] < c[b] : a < b;
    });
    vector<int> sv(n);
    for (int i = 0; i < n; ++i) sv[i] = c[ord[i]];

    int m;
    scanf("%d", &m);
    while (m--) {
        int x;
        scanf("%d", &x);
        int k = int(upper_bound(sv.begin(), sv.end(), x) - sv.begin()); // 第一个 > x
        printf("%d\n", k < n ? ord[k] + 1 : 0);
    }
    return 0;
}
