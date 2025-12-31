// 蓝桥杯 2024 国赛 C/C++ B 组 · A · 合法密码
// 题意：统计给定字符串中长度 8~16、且至少含 1 个数字字符和 1 个符号字符的子串个数。
// 做法：枚举左端点，向右扩展右端点，边走边累计数字/符号标志，满足长度与两类字符条件即计数。
// 复杂度：O(n^2)，本题字符串 n=100；结果填空题，答案 400（枚举与前缀和两条路径互证）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s =
        "kfdhtshmrw4nxg#f44ehlbn33ccto#mwfn2waebry#3qd1ubwyhcyuavuajb#"
        "vyecsycuzsmwp31ipzah#catatja3kaqbcss2th";
    int n = (int)s.size();
    long long ans = 0;
    for (int l = 0; l < n; ++l) {
        bool hasDigit = false, hasSymbol = false;
        for (int r = l; r < n && r - l + 1 <= 16; ++r) {
            if (isdigit((unsigned char)s[r])) {
                hasDigit = true;
            } else if (isalpha((unsigned char)s[r])) {
                // 字母既不是数字也不是符号，跳过
            } else {
                hasSymbol = true;
            }
            if (r - l + 1 >= 8 && hasDigit && hasSymbol) ++ans;
        }
    }
    cout << ans << "\n";
    return 0;
}
