// 蓝桥杯 2023 国赛 C/C++ C 组 · D · 定时任务
// 洛谷 P12240  https://www.luogu.com.cn/problem/P12240
// 题意：解析简化版 SimpleCron 表达式（秒 分 时 日 月），统计 2023 全年任务执行次数。
// 做法：每个域解析成允许值集合；秒/分/时直接取集合大小，日域需结合各月天数统计合法 (月,日) 对数。
// 复杂度：域长度很小，枚举即可。
#include <bits/stdc++.h>
using namespace std;

// 解析一个 cron 域，支持 *、枚举逗号、范围 a-b
set<int> parseField(const string& s, int lo, int hi) {
    set<int> res;
    if (s == "*") {
        for (int x = lo; x <= hi; ++x) res.insert(x);
        return res;
    }
    stringstream ss(s);
    string part;
    while (getline(ss, part, ',')) {
        size_t dash = part.find('-');
        if (dash == string::npos) {
            res.insert(stoi(part));
        } else {
            int a = stoi(part.substr(0, dash));
            int b = stoi(part.substr(dash + 1));
            for (int x = a; x <= b; ++x) res.insert(x);
        }
    }
    return res;
}

int main() {
    string sec, minute, hour, day, month;
    cin >> sec >> minute >> hour >> day >> month;

    set<int> S = parseField(sec, 0, 59);
    set<int> M = parseField(minute, 0, 59);
    set<int> H = parseField(hour, 0, 23);
    set<int> D = parseField(day, 1, 31);
    set<int> Mo = parseField(month, 1, 12);

    int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};  // 2023 非闰年

    long long dayCount = 0;
    for (int m : Mo) {
        for (int d : D) {
            if (d <= dim[m]) ++dayCount;
        }
    }

    long long ans = 1LL * S.size() * M.size() * H.size() * dayCount;
    cout << ans << "\n";
    return 0;
}
