// 蓝桥杯 2025 省赛 第二场 C/C++ A 组 · B · 双子星的讯息
// 题意：求正整数 n 的个数，使 n+20255202 与 n+10244201 同时是完全平方数（结果填空题，输出答案）。
// 做法：设 n+20255202=a^2、n+10244201=b^2（a>b>0），相减得 (a-b)(a+b)=10011001。
//       枚举 10011001 的因数对 d<e（d*e=N），a=(d+e)/2、b=(e-d)/2，n=b^2-10244201，只保留 n>0 的。
//       N 为奇数，故 d、e 同为奇数，a、b 必为整数，不需要额外判奇偶。
// 复杂度 O(sqrt(N))；答案 14。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    const ll A = 20255202, B = 10244201;
    const ll N = A - B;              // 10011001 = 7*11*13*73*137
    ll ans = 0;
    for (ll d = 1; d * d <= N; ++d) {
        if (N % d) continue;
        ll e = N / d;
        if (d == e) continue;        // d<e 才对应 b>0
        if ((d + e) & 1) continue;   // 奇偶不同则 a、b 不是整数
        ll a = (d + e) / 2, b = (e - d) / 2;
        ll n = b * b - B;            // 等于 a*a - A，两式必然一致
        if (n > 0) ++ans;            // n 必须是正整数
    }
    cout << ans << "\n";             // 14
    return 0;
}
