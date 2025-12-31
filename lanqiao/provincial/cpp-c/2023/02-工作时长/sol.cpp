// 蓝桥杯 2023 省赛 C/C++ C 组 · B · 工作时长
//
// 题意：给定 2022 年打乱的打卡时间（yyyy-MM-dd HH:mm:ss），每次上班、下班各打一次卡，
//       求全年工作时长总和（秒）。数据文件：samples/records.txt，从标准输入读入。
// 做法：把所有时间点换算成秒后排序，相邻两两配对（第 1、2 个为一组，第 3、4 个为一组，…），
//       累加每组的差值。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> t;
    char line[64];
    while (scanf(" %63[^\n]", line) == 1) {
        int y, mo, d, h, mi, s;
        if (sscanf(line, "%d-%d-%d %d:%d:%d", &y, &mo, &d, &h, &mi, &s) != 6) continue;
        long long days = (long long)y * 372 + (mo - 1) * 31 + (d - 1);   // 仅需保序
        t.push_back(((days * 24 + h) * 60 + mi) * 60 + s);
    }
    sort(t.begin(), t.end());
    long long ans = 0;
    for (size_t i = 0; i + 1 < t.size(); i += 2) ans += t[i + 1] - t[i];
    printf("%lld\n", ans);   // 5101913
    return 0;
}
