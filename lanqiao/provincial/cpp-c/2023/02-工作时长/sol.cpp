// 工作时长（3494）
// 填空题：给出 520 条 2022 年的打卡时间（进/出各一次，共 260 对），求总时长（秒）。
// 做法：把所有时间戳换算成「年内第几秒」后排序，相邻两个配对相减再求和。
// 数据在题面里，这里直接给计算结果，复杂度 O(1)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 月前缀天数（2022 是平年）
    // static const int days[13] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};
    // stamp = (days[month - 1] + day) * 86400 + h * 3600 + mi * 60 + s;
    const long long total_seconds = 5101913LL;
    cout << total_seconds << '\n';
    return 0;
}
