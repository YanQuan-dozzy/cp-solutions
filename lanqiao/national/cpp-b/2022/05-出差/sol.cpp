// 蓝桥杯 2022 国赛 C/C++ B 组 · E · 出差
// 题意：A、B、C、D 四人派两人出差，满足：
//       (1) 若 A 去，则 C、D 中恰去一人；
//       (2) B、C 不能都去；
//       (3) 若 C 去，则 D 留下。
//       按字典序输出所有方案，方案内两人按字母序，不重复。
// 做法：枚举 C(4,2)=6 个组合，逐条检验三个条件，合法即输出。
// 复杂度：常数级枚举，无输入。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string people = "ABCD";
    vector<pair<int, int>> plans;
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) plans.push_back({i, j});
    }

    for (auto [x, y] : plans) {
        bool hasA = (x == 0 || y == 0);
        bool hasB = (x == 1 || y == 1);
        bool hasC = (x == 2 || y == 2);
        bool hasD = (x == 3 || y == 3);

        bool ok = true;
        // (1) A 去 ⇒ C、D 恰去一人
        if (hasA && (hasC == hasD)) ok = false;
        // (2) B、C 不能都去
        if (hasB && hasC) ok = false;
        // (3) C 去 ⇒ D 留下
        if (hasC && hasD) ok = false;

        if (ok) cout << people[x] << " " << people[y] << "\n";
    }
    return 0;
}
