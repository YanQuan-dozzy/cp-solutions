// 蓝桥杯 2025 省赛 研究生组 · D · 最大数字
//
// 题意：把 1..n 的二进制表示任意排列后依次拼接，使得到的二进制数最大，输出其十进制值。
// 做法：拼接后长度固定，按经典「最大数」比较器排序：a+b > b+a 则 a 在前。
//       拼出的二进制串最长约 1.4e5 位，用「每 30 位一块」做大整数（base 1e9）转十进制。
// 复杂度：O(n log n * L) + O(bits * limbs / 30)
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> s(n);
    for (int i = 1; i <= n; ++i) {
        int x = i;
        while (x) { s[i - 1].push_back(char('0' + (x & 1))); x >>= 1; }
        reverse(s[i - 1].begin(), s[i - 1].end());
    }
    sort(s.begin(), s.end(), [](const string& a, const string& b) { return a + b > b + a; });

    string bits;
    bits.reserve(200000);
    for (auto& t : s) bits += t;

    // base 1e9 大整数：value = value * 2^30 + chunk
    const ull BASE = 1000000000ULL;
    vector<ull> num(1, 0);
    for (size_t pos = 0; pos < bits.size(); ) {
        size_t len = min<size_t>(30, bits.size() - pos);
        ull chunk = 0, mul = 1;
        for (size_t k = 0; k < len; ++k) {
            chunk = (chunk << 1) | (bits[pos + k] - '0');
            mul <<= 1;
        }
        ull carry = chunk;
        for (auto& limb : num) {
            unsigned __int128 cur = (unsigned __int128)limb * mul + carry;
            limb = (ull)(cur % BASE);
            carry = (ull)(cur / BASE);
        }
        while (carry) { num.push_back(carry % BASE); carry /= BASE; }
        pos += len;
    }
    printf("%llu", num.back());
    for (int i = (int)num.size() - 2; i >= 0; --i) printf("%09llu", num[i]);
    puts("");
    return 0;
}
