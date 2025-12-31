#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x < 1700) ++cnt;   // 真实规则：统计评级分低于 1700 的人数
    }
    cout << cnt << '\n';
    return 0;
}
