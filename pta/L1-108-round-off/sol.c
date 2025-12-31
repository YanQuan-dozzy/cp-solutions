#include <stdio.h>

int main(void) {
    long long N;
    if (scanf("%lld", &N) != 1) return 0;
    long long p = 1;
    while (p * 2 <= N) p *= 2;
    printf("%lld\n", p);
    return 0;
}
