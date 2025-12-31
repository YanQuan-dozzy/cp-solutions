// 蓝桥杯 2026 省赛 研究生组 · R · 解题速度对决
//
// 题意：n 道题。小蓝每题 t1 分钟，做完第 i 题休息 i*d1 分钟；小红每题 t2，休息 i*d2。
//       求谁先完成（BLUE / RED / DRAW）。
// 做法：总时间 = n*t + d * (1+2+...+(n-1)) = n*t + d*n*(n-1)/2（最后一题后不必再休息）。
// 复杂度：O(1) / 组
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n, t1, d1, t2, d2;
        scanf("%lld %lld %lld %lld %lld", &n, &t1, &d1, &t2, &d2);
        ll blue = n * t1 + d1 * (n * (n - 1) / 2);
        ll red = n * t2 + d2 * (n * (n - 1) / 2);
        if (blue < red) puts("BLUE");
        else if (blue > red) puts("RED");
        else puts("DRAW");
    }
    return 0;
}
