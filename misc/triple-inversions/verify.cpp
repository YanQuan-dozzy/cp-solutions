// Random stress test: O(n^3) brute force vs Fenwick-tree solution.
#include <bits/stdc++.h>
using namespace std;

int main() {
    mt19937 rng(20261130);
    for (int t = 0; t < 2000; t++) {
        int n = 3 + (int)(rng() % 12);          // n in [3, 14]
        vector<int> a(n + 1);
        iota(a.begin() + 1, a.end(), 1);
        shuffle(a.begin() + 1, a.end(), rng);

        long long brute = 0;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                for (int k = j + 1; k <= n; k++)
                    if (a[i] > a[j] && a[j] > a[k]) brute++;

        vector<int> bit1(n + 1, 0), bit2(n + 1, 0);
        auto upd = [](vector<int>& b, int nn, int i) { for (; i <= nn; i += i & -i) b[i]++; };
        auto qry = [](vector<int>& b, int i) { int s = 0; for (; i > 0; i -= i & -i) s += b[i]; return s; };

        vector<long long> L(n + 1, 0), R(n + 1, 0);
        for (int j = 1; j <= n; j++) { L[j] = (j - 1) - qry(bit1, a[j]); upd(bit1, n, a[j]); }
        for (int j = n; j >= 1; j--) { R[j] = qry(bit2, a[j] - 1); upd(bit2, n, a[j]); }
        long long fast = 0;
        for (int j = 1; j <= n; j++) fast += L[j] * R[j];

        if (brute != fast) {
            printf("MISMATCH at t=%d n=%d: brute=%lld fast=%lld\nperm:", t, n, brute, fast);
            for (int v : a) printf(" %d", v);
            printf("\n");
            return 1;
        }
    }
    printf("All 2000 random tests passed (n in [3,14]).\n");
    return 0;
}
