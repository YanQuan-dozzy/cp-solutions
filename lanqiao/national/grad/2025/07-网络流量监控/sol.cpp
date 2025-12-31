// 蓝桥杯 2025 国赛 研究生组 · G · 网络流量监控
// 题意：每条路径模式带风险等级，* 匹配任意一段，** 匹配零或多段；查询取最高匹配等级，否则 SAFE。
// 做法：按 '/' 切分逐段匹配。无通配符要求段数与每段相等；单 * 占一段；
//       双 * 位于 w 时，左侧 w 段与右侧剩余段分别前缀/后缀匹配，中间任意段。
// 复杂度：n<=1e4，m<=1e3，逐模式比对即可。
#include <bits/stdc++.h>
using namespace std;

vector<string> split(const string& s) {
    vector<string> res;
    string cur;
    for (char c : s) {
        if (c == '/') { res.push_back(cur); cur.clear(); }
        else cur += c;
    }
    res.push_back(cur);
    return res;
}

bool match(const vector<string>& p, const vector<string>& q) {
    bool hasStar = false, hasDouble = false;
    for (const string& s : p) {
        if (s == "*") hasStar = true;
        if (s == "**") hasDouble = true;
    }
    if (!hasStar && !hasDouble) {
        if (p.size() != q.size()) return false;
        for (size_t i = 0; i < p.size(); ++i) if (p[i] != q[i]) return false;
        return true;
    }
    if (hasStar && !hasDouble) {
        if (p.size() != q.size()) return false;
        for (size_t i = 0; i < p.size(); ++i)
            if (p[i] != "*" && p[i] != q[i]) return false;
        return true;
    }
    // 单个 **
    int w = -1;
    for (size_t i = 0; i < p.size(); ++i) if (p[i] == "**") w = (int)i;
    int left = w, right = (int)p.size() - w - 1;
    if ((int)q.size() < left + right) return false;
    for (int i = 0; i < left; ++i) if (p[i] != q[i]) return false;
    for (int i = 0; i < right; ++i)
        if (p[p.size() - 1 - i] != q[q.size() - 1 - i]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, vector<string>>> patterns;
    for (int i = 0; i < n; ++i) {
        int level; string p;
        cin >> level >> p;
        patterns.push_back({level, split(p)});
    }

    int m;
    cin >> m;
    while (m--) {
        string q;
        cin >> q;
        auto qs = split(q);
        int best = -1;
        for (const auto& [level, pat] : patterns)
            if (match(pat, qs)) best = max(best, level);
        if (best < 0) cout << "SAFE\n";
        else cout << "ALERT: " << best << "\n";
    }
    return 0;
}
