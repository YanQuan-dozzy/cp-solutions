#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 最少砝码：砝码可放天平两边，k 个砝码能覆盖 1 ~ (3^k-1)/2
// 找最小的 k 使 (3^k-1)/2 >= N
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    ll cover = 0, k = 0, w = 1;   // cover=(3^k-1)/2, w=3^k
    while (cover < n) {
        w *= 3;
        cover = (w - 1) / 2;
        ++k;
    }
    cout << k << '\n';
    return 0;
}
