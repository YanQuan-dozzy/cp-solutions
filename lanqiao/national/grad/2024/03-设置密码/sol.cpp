// 设置密码（20140）
// 按字符类别给密码强度分级：
//   含非法字符 → 0
//   长度 ≥12 且（四类齐全 或 三类且特殊字符 ≥3 种）→ 3
//   长度 ≥8 且至少两类 → 2
//   长度 ≥6 → 1
//   其余 → 0
// 四类：大写字母、小写字母、数字、特殊字符（~!@#$%^&*()_）
// 复杂度：O(T * L)
#include <bits/stdc++.h>
using namespace std;

static const string SPECIAL = "~!@#$%^&*()_";

static int categoryOf(char c) {
    if (c >= 'A' && c <= 'Z') return 0;
    if (c >= 'a' && c <= 'z') return 1;
    if (c >= '0' && c <= '9') return 2;
    if (SPECIAL.find(c) != string::npos) return 3;
    return -1;                       // 非法字符
}

static void judge(const string &pwd) {
    bool used[4] = {false, false, false, false};
    set<char> specials;

    for (char c : pwd) {
        int k = categoryOf(c);
        if (k < 0) { cout << 0 << '\n'; return; }
        used[k] = true;
        if (k == 3) specials.insert(c);
    }

    int kinds = 0;
    for (bool b : used) kinds += b;
    const int len = (int)pwd.size();

    if (len >= 12 && (kinds == 4 || (kinds == 3 && (int)specials.size() >= 3))) cout << 3 << '\n';
    else if (len >= 8 && kinds >= 2) cout << 2 << '\n';
    else if (len >= 6) cout << 1 << '\n';
    else cout << 0 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (T--) {
        string pwd;
        getline(cin, pwd);
        judge(pwd);
    }
    return 0;
}
