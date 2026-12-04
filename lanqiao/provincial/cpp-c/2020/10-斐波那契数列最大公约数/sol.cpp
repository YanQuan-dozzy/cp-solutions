#include <bits/stdc++.h>
using namespace std;

// 斐波那契数列最大公约数：gcd(F_a, F_b) = F_gcd(a,b)
// gcd(2020,520)=20，答案是 F_20 = 6765
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long a = 1, b = 1;   // F1, F2
    for (int i = 3; i <= 20; ++i) {
        unsigned long long c = a + b;
        a = b;
        b = c;
    }
    cout << b << '\n';
    return 0;
}
