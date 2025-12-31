#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    for (int k = 31; k >= 1; --k) {
        long long s = 0, foundM = -1;
        for (long long m = 1;; ++m) {
            long long term = 1;
            bool over = false;
            for (int t = 0; t < k; ++t) {
                if (term > n / m) { over = true; break; }
                term *= m;
            }
            if (over) break;
            s += term;
            if (s == n) { foundM = m; break; }
            if (s > n) break;
        }
        if (foundM != -1) {
            for (long long i = 1; i <= foundM; ++i) {
                if (i > 1) cout << '+';
                cout << i << '^' << k;
            }
            cout << '\n';
            return 0;
        }
    }
    cout << "Impossible for " << n << ".\n";
    return 0;
}
