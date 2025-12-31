// 蓝桥杯 2023 国赛 研究生组 · C · 整数变换
// 题意：整数 n 每分钟变为 n 减去自身各数位之和，求多少分钟后变为 0。
// 做法：直接模拟 n ← n - digit_sum(n)，直到 n=0 并计数。
// 复杂度：步数即答案，最坏 n=1e9 约 2.5e7 步，-O2 下 1 秒内可完成。
#include <bits/stdc++.h>
using namespace std;

// 计算 x 的十进制数位和
int digitSum(long long x) {
    int r = 0;
    while (x > 0) {
        r += x % 10;
        x /= 10;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    long long ans = 0;
    while (n > 0) {
        n -= digitSum(n);
        ++ans;
    }
    cout << ans << "\n";
    return 0;
}
