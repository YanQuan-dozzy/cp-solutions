#include <bits/stdc++.h>
using namespace std;

int main() {
    int w, p;
    cin >> w >> p;

    double ans = 20000000.0 / (9.8 * w * p);
    cout << fixed << setprecision(3) << ans << '\n';
    return 0;
}
