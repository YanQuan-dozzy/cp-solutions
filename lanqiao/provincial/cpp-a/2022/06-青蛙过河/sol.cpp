// 蓝桥杯 2022 省赛 C/C++ A 组 F · 青蛙过河
//
// 题意：河宽 n，位置 i(1<=i<=n-1) 处有高度 H_i 的石头（青蛙每次起跳消耗起跳石 1 点高度），
//       要往返 2x 次（去 x 次、回 x 次），每次跳跃距离不超过 y，求最小可行的 y。
// 做法：二分 y。判定：把「能否完成 2x 次过河」看成网络流——石头高度是点容量，
//       0 号为家、n 号为对岸（容量无穷），可跳边为 p->q 且 0<q-p<=y。
//       由最大流最小割，割只可能横切 y 个连续石头位置，故可行 <=>
//       任意连续 y 块石头的高度和 >= 2x（y >= n 时没有这样的窗口，直接可行）。
//       前缀和 O(1) 判每个窗口，窗口和随 y 增大单调不降，二分成立。
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;
int n;
ll x, pre[MAXN];

bool check(int y) {
    if (y >= n) return true;                        // 一步从家跳到对岸
    for (int i = 1; i + y - 1 <= n - 1; ++i)         // 连续 y 块石头 [i, i+y-1]
        if (pre[i + y - 1] - pre[i - 1] < 2 * x) return false;
    return true;
}

int main() {
    scanf("%d %lld", &n, &x);
    pre[0] = 0;
    for (int i = 1; i <= n - 1; ++i) {
        ll h;
        scanf("%lld", &h);
        pre[i] = pre[i - 1] + h;
    }
    pre[n] = pre[n - 1];                            // 只是为了下标安全
    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
