// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · G · 乘法表
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8723）
//
// 题意：给定进制 P（2 <= P <= 36），按「i*1=… i*2=… … i*i=…」的顺序输出 P 进制乘法表，
//       第 i 行有 i 项，行内用单个空格分隔；P 进制中 >= 10 的数字用大写字母 A、B、C…
//       表示。乘数顺序固定为 i*j（不能交换），乘积与乘数都要写成 P 进制。
// 做法：双重循环 i = 1..P-1、j = 1..i，用 conv() 把整数转成 P 进制串后拼接输出。
// 复杂度：O(P^3) 字符量级（P <= 36，可忽略）。
#include <bits/stdc++.h>
using namespace std;

static int P;

static string conv(int x) {          // 十进制 -> P 进制，>=10 的数位用大写字母
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        int d = x % P;
        s += (d < 10 ? char('0' + d) : char('A' + d - 10));
        x /= P;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    if (scanf("%d", &P) != 1) return 0;
    for (int i = 1; i < P; ++i) {
        for (int j = 1; j <= i; ++j) {
            if (j > 1) putchar(' ');
            printf("%s*%s=%s", conv(i).c_str(), conv(j).c_str(), conv(i * j).c_str());
        }
        putchar('\n');
    }
    return 0;
}
