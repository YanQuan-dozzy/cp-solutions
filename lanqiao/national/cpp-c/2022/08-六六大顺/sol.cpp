// 蓝桥杯 2022 国赛 C/C++ C 组 · H · 六六大顺
// 题意：a_i 为 i 个 6 组成的数，b_i=a_i²，求 B 前 n 项和；n 可达 10^7，结果为大整数。
// 做法：由 b_i = 4/9(10^{2i}-2·10^i+1)，求和 S = 4/9(Σ10^{2i}-2Σ10^i+n)。
//       用逐位十进制数组先算分子（借位处理负数），最后整体除以 9 输出。复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;

    vector<long long> mag(2 * n + 5, 0);
    mag[0] = 4LL * n % 10;
    mag[1] = 4LL * n / 10;
    for (int i = 1; i <= n; ++i) {
        mag[i << 1] = 4;
        mag[i] -= 8;
        mag[i + 1] += mag[i] / 10;
        mag[i] %= 10;
        if (mag[i] < 0) { mag[i] += 10; --mag[i + 1]; }
    }
    for (int i = n + 1; mag[i] < 0; ++i) {
        mag[i + 1] += mag[i] / 10;
        mag[i] %= 10;
        mag[i] += 10;
        --mag[i + 1];
    }

    string out;
    for (int i = 2 * n - 1; i >= 0; --i) {
        mag[i] += 10 * mag[i + 1];
        out += char('0' + mag[i] / 9);
        mag[i] %= 9;
    }
    size_t pos = out.find_first_not_of('0');
    cout << (pos == string::npos ? "0" : out.substr(pos)) << "\n";
    return 0;
}
