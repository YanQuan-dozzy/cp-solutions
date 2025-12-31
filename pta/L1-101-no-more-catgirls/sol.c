#include <stdio.h>
#include <string.h>

#define BUFSZ (1 << 20)

static char s[BUFSZ];
static char words[128][32];

static void strip_eol(char *t) {
    size_t l = strlen(t);
    while (l > 0 && (t[l - 1] == '\n' || t[l - 1] == '\r')) t[--l] = '\0';
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }

    for (int i = 0; i < n; ++i) {
        if (fgets(words[i], sizeof(words[i]), stdin) == NULL) words[i][0] = '\0';
        strip_eol(words[i]);
    }

    int m;
    if (scanf("%d", &m) != 1) return 0;

    if (m == 0) {
        fputs("0\nHe Xie Ni Quan Jia!", stdout);
        return 0;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) { }
    if (fgets(s, sizeof(s), stdin) == NULL) s[0] = '\0';
    strip_eol(s);

    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        size_t wl = strlen(words[i]);
        if (wl == 0) continue;
        char *p;
        while ((p = strstr(s, words[i])) != NULL) {
            size_t idx = (size_t)(p - s);
            ++cnt;
            memmove(s + idx + 3, s + idx + wl, strlen(s + idx + wl) + 1);
            memcpy(s + idx, "-_-", 3);
        }
    }

    if (cnt >= m) {
        printf("%d\nHe Xie Ni Quan Jia!", cnt);
        return 0;
    }

    char *p;
    while ((p = strstr(s, "-_-")) != NULL) {
        size_t idx = (size_t)(p - s);
        memmove(s + idx + 10, s + idx + 3, strlen(s + idx + 3) + 1);
        memcpy(s + idx, "<censored>", 10);
    }
    fputs(s, stdout);
    return 0;
}
