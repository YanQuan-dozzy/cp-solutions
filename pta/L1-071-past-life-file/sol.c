#include <stdio.h>

int main(void)
{
    int n, m;
    char s[256];
    if (scanf("%d %d", &n, &m) != 2) return 0;
    while (m-- > 0) {
        if (scanf("%255s", s) != 1) return 0;
        long long v = 0;
        for (int i = 0; i < n; ++i) v = v * 2 + (s[i] == 'n' ? 1 : 0);
        printf("%lld\n", v + 1);
    }
    return 0;
}
