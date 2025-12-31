#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    while (m--) {
        char s[64];
        scanf("%s", s);
        long long v = 0;
        for (int i = 0; i < n; ++i) v = v * 2 + (s[i] == 'n' ? 1 : 0);
        printf("%lld\n", v + 1);
    }
    return 0;
}
