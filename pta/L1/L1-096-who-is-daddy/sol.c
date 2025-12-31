#include <stdio.h>
#include <stdlib.h>

static int digitSum(const char *s) {
    int r = 0;
    for (; *s; ++s) r += *s - '0';
    return r;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        char a[64], b[64];
        if (scanf("%63s %63s", a, b) != 2) break;
        int sa = digitSum(a), sb = digitSum(b);
        long long va = strtoll(a, NULL, 10), vb = strtoll(b, NULL, 10);
        int aOk = (sb != 0) && (va % sb == 0);
        int bOk = (sa != 0) && (vb % sa == 0);
        if (aOk == bOk) puts(va > vb ? "A" : "B");
        else puts(aOk ? "A" : "B");
    }
    return 0;
}
