// 蓝桥杯 2022 国赛 C/C++ A 组 · G · 选素数
// 题意：一次操作选素数 p<x，把 x 加到不小于 x 的最小 p 的倍数；经过两次操作得到 n，
//       求最小初始 x0；无解输出 -1。
// 做法：反向倒推。若目标为 m，选它的某个素因子 p，前驱 x∈[m-p+1,m]；
//       一步内最小前驱 f(m)=m-pmax(m)+1（pmax 为最大质因子），素数/1 无前驱。
//       第一次倒推：x1∈[f(n),n]；第二次倒推：x0=min f(x1)，枚举该区间取最小即可。
// 复杂度：线性/埃氏筛 O(n log n)，n≤1e6。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000;
int pmax[MAXN + 1];  // 最大质因子

void sieve(int n) {
    for (int i = 2; i <= n; ++i) {
        if (pmax[i] == 0) {
            pmax[i] = i;
            for (int j = i + i; j <= n; j += i)
                pmax[j] = max(pmax[j], i);
        }
    }
}

// 一步倒推的最小前驱；无解返回 -1
long long f(int m) {
    if (m < 2 || pmax[m] == m) return -1;
    return m - pmax[m] + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    sieve(n);

    if (n < 2 || pmax[n] == n) {  // n 是素数或 1，不可能由两步得到
        cout << -1 << '\n';
        return 0;
    }

    long long low = f(n);
    long long ans = LLONG_MAX;
    for (int x1 = (int)low; x1 <= n; ++x1) {
        long long x0 = f(x1);
        if (x0 > 0) ans = min(ans, x0);
    }
    if (ans == LLONG_MAX) cout << -1 << '\n';
    else cout << ans << '\n';
    return 0;
}
