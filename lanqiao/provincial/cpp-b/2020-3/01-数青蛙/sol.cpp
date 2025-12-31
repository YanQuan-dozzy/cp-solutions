// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · A · 数青蛙
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8721 填空问题 A）
//
// 题意：把 n = 1..20 的「n 只青蛙 n 张嘴，2n 只眼睛 4n 条腿」逐句完整写出，
//       数一共有多少个汉字（标点不计），数字按汉语读法计字：
//       2 单独出现读「两」，在数内部读「二」（如十二）；10 读「十」，22 读「二十二」。
// 做法：写一个 cn() 生成 1..99 的汉语读法，每句固定结构为
//       「(n)只青蛙(n)张嘴，(2n)只眼睛(4n)条腿」，汉字数 = |cn(n)|*2 + |cn(2n)| + |cn(4n)| + 10，
//       对 n = 1..20 累加即可。
// 复杂度：O(20)。答案 353。
#include <bits/stdc++.h>
using namespace std;

static int len(const string &s) {  // UTF-8 汉字个数（汉字为 3 字节，首字节非 10xxxxxx）
    int c = 0;
    for (unsigned char ch : s)
        if ((ch & 0xC0) != 0x80) ++c;
    return c;
}

static string inner(int d) {  // 数字出现在数内部时的读法（2 -> 二）
    static const char *A[] = {"零", "一", "二", "三", "四", "五", "六", "七", "八", "九"};
    return A[d];
}

// 1 <= n <= 99 的汉语读法，独立成词时 2 读「两」
static string cn(int n) {
    if (n == 2) return "两";            // 单独出现：「两只眼睛」
    if (n < 10) return inner(n);
    if (n == 10) return "十";           // 10 读「十」
    string s;
    int t = n / 10, o = n % 10;
    if (t > 1) s += inner(t);           // 20 -> 二十（内部的 2 读「二」）
    s += "十";
    if (o) s += inner(o);
    return s;
}

int main() {
    long long total = 0;                // 汉字总数
    int per[21] = {0};                  // per[n] 用于打印明细
    for (int n = 1; n <= 20; ++n) {
        // 「n只青蛙」 = |cn(n)|+3，「n张嘴」 = |cn(n)|+2
        // 「2n只眼睛」 = |cn(2n)|+3，「4n条腿」 = |cn(4n)|+2
        int cur = len(cn(n)) * 2 + len(cn(2 * n)) + len(cn(4 * n)) + 10;
        per[n] = cur;
        total += cur;
        fprintf(stderr, "n=%2d  %s只青蛙%s张嘴，%s只眼睛%s条腿  -> %d 字\n",
                n, cn(n).c_str(), cn(n).c_str(), cn(2 * n).c_str(), cn(4 * n).c_str(), cur);
    }
    printf("%lld\n", total);
    return 0;
}
