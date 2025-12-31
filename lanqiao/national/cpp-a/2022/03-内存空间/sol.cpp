// 蓝桥杯 2022 国赛 C/C++ A 组 · C · 内存空间
// 题意：统计所有变量定义语句占用的总字节数，按 GB/MB/KB/B 优先大单位输出，为 0 的单位省略。
// 做法：逐行解析。非数组语句按类型统计变量个数（String 统计引号内字符长度）；
//       数组语句提取 [] 内的长度，按 int=4、long=8 计费。总字节数再按 1024 逐级换算。
// 复杂度：O(语句总长度)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore();

    long long total = 0;  // 总字节数，不超过 1GB，用 long long 保险

    for (int t = 0; t < T; ++t) {
        string line;
        getline(cin, line);

        bool isArray = line.find("[]") != string::npos || line.find("new") != string::npos;

        if (isArray) {
            // 数组：int[] 每个元素 4 字节，long[] 每个元素 8 字节
            int base = (line[0] == 'i') ? 4 : 8;
            // 提取每一对 [] 中的数组长度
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
            // String：统计每对引号内的字符长度；引号为 ASCII " 或 UTF-8 三字节弯引号(E2 80 9C/9D)
            for (size_t i = 0; i < line.size();) {
                unsigned char c = (unsigned char)line[i];
                if (c == '"') {
                    ++i;
                    int len = 0;
                    while (i < line.size() && line[i] != '"') { ++len; ++i; }
                    ++i;
                    total += len;
                } else if (c == 0xE2) {
                    i += 3;  // 跳过开引号整段
                    int len = 0;
                    while (i < line.size() && line[i] != '"' &&
                           (unsigned char)line[i] != 0xE2) { ++len; ++i; }
                    if (i < line.size() && (unsigned char)line[i] == 0xE2) i += 3;  // 跳过闭引号
                    total += len;
                } else {
                    ++i;
                }
            }
        } else {
            // 普通整型/长整型：每个 '=' 对应一个变量
            int base = (line[0] == 'i') ? 4 : 8;
            int vars = 0;
            for (char ch : line) if (ch == '=') ++vars;
            total += 1LL * base * vars;
        }
    }

    // 按 1024 逐级拆分到 GB/MB/KB/B
    long long unit[4];
    const char *name[4] = {"GB", "MB", "KB", "B"};
    unit[3] = total % 1024;
    total /= 1024;
    unit[2] = total % 1024;
    total /= 1024;
    unit[1] = total % 1024;
    total /= 1024;
    unit[0] = total;

    for (int i = 0; i < 4; ++i) {
        if (unit[i] != 0) cout << unit[i] << name[i];
    }
    cout << '\n';
    return 0;
}
