#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!getline(cin, s)) return 0;
    int n = (int)s.size();
    int ans = 0;
    for (int c = 0; c < n; ++c) {
        // 奇数长度
        int l = c, r = c;
        while (l >= 0 && r < n && s[l] == s[r]) { ans = max(ans, r - l + 1); --l; ++r; }
        // 偶数长度
        l = c; r = c + 1;
        while (l >= 0 && r < n && s[l] == s[r]) { ans = max(ans, r - l + 1); --l; ++r; }
    }
    printf("%d\n", ans);
    return 0;
}
