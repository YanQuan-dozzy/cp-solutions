#include <stdio.h>
#include <string.h>

static char s[4096], buf[4096], clip[4096], pat[16];

int main(void) {
    if (scanf("%4095s", s) != 1) return 0;
    int n;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        int a, b;
        char c[16], d[16];
        scanf("%d %d %15s %15s", &a, &b, c, d);
        int cliplen = b - a + 1;
        int len = (int)strlen(s);

        memcpy(clip, s + a - 1, (size_t)cliplen);
        clip[cliplen] = '\0';

        /* 删除 s[a-1, b) */
        memmove(s + a - 1, s + b, (size_t)(len - b) + 1);

        strcpy(pat, c);
        strcat(pat, d);
        int plen = (int)strlen(pat);

        char *hit = strstr(s, pat);
        if (hit == NULL) {
            strcat(s, clip);
        } else {
            int idx = (int)(hit - s);
            char *w = buf;
            memcpy(w, s, (size_t)idx); w += idx;
            size_t lc = strlen(c);
            memcpy(w, c, lc); w += lc;
            memcpy(w, clip, (size_t)cliplen); w += cliplen;
            size_t ld = strlen(d);
            memcpy(w, d, ld); w += ld;
            strcpy(w, s + idx + plen);
            strcpy(s, buf);
        }
    }
    puts(s);
    return 0;
}
