#include <bits/stdc++.h>
using namespace std;

// 3 的倍数：判断三个数里是否存在两个数之和是 3 的倍数
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long a, b, c;
    cin >> a >> b >> c;
    bool ok = (a + b) % 3 == 0 || (a + c) % 3 == 0 || (b + c) % 3 == 0;
    cout << (ok ? "yes" : "no") << '\n';
    return 0;
}
