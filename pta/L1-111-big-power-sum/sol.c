#include <stdio.h>

int main(void) {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;

    for (int k = 31; k >= 1; --k) {
        long long s = 0, foundM = -1;
        for (long long m = 1;; ++m) {
            long long term = 1;
            int over = 0;
            for (int t = 0; t < k; ++t) {
                if (term > n / m) { over = 1; break; }
                term *= m;
            }
            if (over) break;
            s += term;
            if (s == n) { foundM = m; break; }
            if (s > n) break;
        }
        if (foundM != -1) {
            for (long long i = 1; i <= foundM; ++i) {
                if (i > 1) putchar('+');
                printf("%lld^%d", i, k);
            }
            putchar('\n');
            return 0;
        }
    }

    printf("Impossible for %lld.\n", n);
    return 0;
}
