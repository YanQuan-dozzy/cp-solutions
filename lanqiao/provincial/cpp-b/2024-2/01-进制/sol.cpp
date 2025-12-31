// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · A · 进制
//
// 题意：求 x ∈ [11,36]，使得 8100178706957568 在 x 进制下只含数字（0~9），不含字母。
// 做法：x 进制下"只含数字"等价于每一位的余数都 < 10；枚举 11..36 做短除法逐位取余即可。
// 复杂度：O(26 · log_x N)。
// 答案：32（8100178706957568 = (76727974180)_32，每一位都 < 10）
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    const ull N = 8100178706957568ULL;
    for (int x = 11; x <= 36; ++x) {
        ull t = N;
        bool ok = true;
        string digits;
        while (t) {
            int d = (int)(t % x);
            if (d >= 10) ok = false;          // 出现字母
            digits += char('0' + d);
            t /= x;
        }
        if (!ok) continue;
        reverse(digits.begin(), digits.end());
        printf("answer: %d  (N = (%s)_%d)\n", x, digits.c_str(), x);
    }
    return 0;
}
