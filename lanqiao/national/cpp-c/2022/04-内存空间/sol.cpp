// 蓝桥杯 2022 国赛 C/C++ C 组 · D · 内存空间
// 题意：统计所有变量定义语句占用的总字节数，按 GB/MB/KB/B 优先大单位输出，为 0 的单位省略。
// 做法：逐行解析。非数组语句按类型统计变量个数（String 统计引号内字符长度）；
//       数组语句提取 [] 内长度，按 int=4、long=8 计费。总字节数再按 1024 逐级换算。
// 复杂度：O(语句总长度)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore();

    long long total = 0;

    for (int t = 0; t < T; ++t) {
        string line;
        getline(cin, line);

        bool isArray = line.find("[]") != string::npos || line.find("new") != string::npos;

        if (isArray) {
            int base = (line[0] == 'i') ? 4 : 8;
            for (size_t i = 0; i < line.size(); ++i) {
                if (line[i] == '[') {
                    ++i;
                    long long sz = 0;
                    while (i < line.size() && isdigit((unsigned char)line[i])) {
                        sz = sz * 10 + (line[i] - '0');
                        ++i;
                    }
                    total += base * sz;
                }
            }
        } else if (line[0] == 'S') {
            for (size_t i = 0; i < line.size();) {
                unsigned char c = (unsigned char)line[i];
                if (c == '"') {
                    ++i;
                    int len = 0;
                    while (i < line.size() && line[i] != '"') { ++len; ++i; }
                    ++i;
                    total += len;
                } else if (c == 0xE2) {
                    i += 3;
                    int len = 0;
                    while (i < line.size() && line[i] != '"' &&
                           (unsigned char)line[i] != 0xE2) { ++len; ++i; }
                    if (i < line.size() && (unsigned char)line[i] == 0xE2) i += 3;
                    total += len;
                } else {
                    ++i;
                }
            }
        } else {
            int base = (line[0] == 'i') ? 4 : 8;
            int vars = 0;
            for (char ch : line) if (ch == '=') ++vars;
            total += 1LL * base * vars;
        }
    }

    long long unit[4];
    const char *name[4] = {"GB", "MB", "KB", "B"};
    unit[3] = total % 1024; total /= 1024;
    unit[2] = total % 1024; total /= 1024;
    unit[1] = total % 1024; total /= 1024;
    unit[0] = total;

    for (int i = 0; i < 4; ++i)
        if (unit[i] != 0) cout << unit[i] << name[i];
    cout << '\n';
    return 0;
}
