#include <bits/stdc++.h>
using namespace std;

mt19937 rng(12345);
int rnd(int l, int r) { return l + (int)(rng() % (r - l + 1)); }

int main(int argc, char** argv) {
    int caseType = atoi(argv[1]);   // 0 = random small (for stress), 1 = max-size perf
    if (caseType == 0) {
        int n = rnd(2, 8);
        int m = rnd(0, 6 * n);
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; ++i) {
            int u = rnd(1, n), v = rnd(1, n);
            while (v == u) v = rnd(1, n);
            printf("%d %d\n", u, v);
        }
        int k = rnd(1, 15);
        printf("%d\n", k);
        for (int i = 0; i < k; ++i) {
            int u = rnd(1, n), v = rnd(1, n);
            while (v == u) v = rnd(1, n);
            printf("%d %d\n", u, v);
        }
    } else {
        int n = 10000, m = 6 * n;
        printf("%d %d\n", n, m);
        // 构造：若干条随机长环 + 随机边，形成多个 SCC，覆盖 worst case
        for (int i = 0; i < n; ++i) {
            int u = i + 1, v = (i + 1) % n + 1;   // 大环 1->2->...->n->1
            printf("%d %d\n", u, v);
        }
        for (int i = n; i < m; ++i) {
            int u = rnd(1, n), v = rnd(1, n);
            while (v == u) v = rnd(1, n);
            printf("%d %d\n", u, v);
        }
        int k = 10000;
        printf("%d\n", k);
        for (int i = 0; i < k; ++i) {
            int u = rnd(1, n), v = rnd(1, n);
            while (v == u) v = rnd(1, n);
            printf("%d %d\n", u, v);
        }
    }
    return 0;
}
