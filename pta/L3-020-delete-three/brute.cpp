// 暴力：枚举所有删除方案（0..3 个），用 set 去重；仅用于小数据对拍
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!getline(cin, s)) return 0;
    int n = (int)s.size();
    set<string> st;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount((unsigned)mask) > 3) continue;
        string t;
        for (int i = 0; i < n; ++i) if (!((mask >> i) & 1)) t.push_back(s[i]);
        st.insert(t);
    }
    printf("%d\n", (int)st.size());
    return 0;
}
