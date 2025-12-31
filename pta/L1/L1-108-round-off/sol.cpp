#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N;
    if (!(cin >> N)) return 0;
    long long p = 1;
    while (p * 2 <= N) p *= 2;
    cout << p << '\n';
    return 0;
}
