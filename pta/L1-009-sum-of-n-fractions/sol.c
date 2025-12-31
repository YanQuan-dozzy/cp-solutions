#include <stdio.h>
#include <stdlib.h>

static long long gcd(long long a, long long b)
{
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main(void)
{
    int n, i;
    long long a = 0, b = 1, c, d, lcp, g;

    if (scanf("%d", &n) != 1)
        return 0;

    for (i = 0; i < n; i++) {
        if (scanf("%lld/%lld", &c, &d) != 2)
            return 0;
        lcp = b / gcd(b, d) * d;          /* 最小公倍数，先除后乘防溢出 */
        a = a * (lcp / b) + c * (lcp / d);
        b = lcp;
        g = gcd(a, b);
        if (g) {
            a /= g;
            b /= g;
        }
    }

    if (a && a / b == 0)
        printf("%lld/%lld\n", a % b, b);
    else if (a % b == 0)
        printf("%lld\n", a / b);
    else
        printf("%lld %lld/%lld\n", a / b, a % b, b);
    return 0;
}
