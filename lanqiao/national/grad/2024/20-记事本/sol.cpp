// 蓝桥杯 2024 国赛 研究生组 · T · 记事本
// 用一个字符串 + 光标下标模拟编辑器：insert 插入文本，nh/nl 左右移动光标，
// dnh/dnl 分别向左/向右删除 n 个字符。复杂度 O(T · |text|)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore();

    string text;
    int cur = 0;  // 光标位置（插入点下标，0..len）

    while (T--) {
        string line;
        getline(cin, line);

        if (line.rfind("insert ", 0) == 0) {
            size_t q1 = line.find('"');
            size_t q2 = line.rfind('"');
            string ins = line.substr(q1 + 1, q2 - q1 - 1);
            text.insert(cur, ins);
            cur += (int)ins.size();
            continue;
        }

        // 形如 7h / 3l / d2h / d1l
        bool del = (line[0] == 'd');
        int p = del ? 1 : 0;
        string num;
        while (p < (int)line.size() && isdigit(line[p])) {
            num.push_back(line[p]);
            ++p;
        }
        char dir = line[p];
        int k = stoi(num);

        if (dir == 'h') {  // 向左
            if (del) {
                int l = max(0, cur - k);
                text.erase(l, cur - l);
                cur = l;
            } else {
                cur = max(0, cur - k);
            }
        } else {  // 'l' 向右
            if (del) {
                int r = min((int)text.size(), cur + k);
                text.erase(cur, r - cur);
            } else {
                cur = min((int)text.size(), cur + k);
            }
        }
    }

    cout << text << "\n";
    return 0;
}
