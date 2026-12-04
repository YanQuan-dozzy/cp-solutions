#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 循环小数：S = 0.d1d2…dq，其中第 p 位到第 q 位是循环节
// S = 非循环部分 + 循环节 / (10^(p-1) * (10^len - 1))，最后约分
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int p, q;
    string digits;
    cin >> p >> q >> digits;
    int prefixLen = p - 1;
    int blockLen = q - p + 1;

    ll prefix = 0;
    for (int i = 0; i < prefixLen; ++i) prefix = prefix * 10 + (digits[i] - '0');
    ll block = 0;
    for (int i = prefixLen; i < q; ++i) block = block * 10 + (digits[i] - '0');

    ll powPrefix = 1;
    for (int i = 0; i < prefixLen; ++i) powPrefix *= 10;
    ll repUnit = 1;                      // 10^blockLen - 1
    for (int i = 0; i < blockLen; ++i) repUnit *= 10;
    --repUnit;

    // S = prefix/powPrefix + block/(powPrefix*repUnit)
    ll num = prefix * repUnit + block;
    ll den = powPrefix * repUnit;
    ll g = __gcd(num, den);
    cout << num / g << ' ' << den / g << '\n';
    return 0;
}
