#include <bits/stdc++.h>
using namespace std;

int main() {
    int n0, n1, n;
    if (scanf("%d %d %d", &n0, &n1, &n) != 3) return 0;
    int best = -1, bi = -1, bj = -1;
    for (int i = 1; i < n; ++i) {
        int j = n - i;
        if (n0 % i || n1 % j) continue;
        int a = n0 / i, b = n1 / j;
        if (a < 2 || b < 2) continue;
        int diff = abs(a - b);
        if (best < 0 || diff < best) { best = diff; bi = i; bj = j; }
    }
    if (bi < 0) puts("No Solution");
    else printf("%d %d\n", bi, bj);
    return 0;
}
