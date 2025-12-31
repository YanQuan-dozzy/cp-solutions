#include <stdio.h>
#include <string.h>
#include <ctype.h>

static char line[8192], a[8192], b[8192], c[8192], d[8192];

static int isword(unsigned char ch)
{
    return isalnum(ch) || ch == '_';
}

/* 把 src 中所有“整词”出现的 pat 换成 rep，结果写入 dst（正则 \bpat\b 的等价手写版） */
static void replace_word(const char *src, char *dst, const char *pat, const char *rep)
{
    size_t n = strlen(src), m = strlen(pat), k = 0, i = 0, rl = strlen(rep);
    while (i < n) {
        if (i + m <= n && strncmp(src + i, pat, m) == 0
            && (i == 0 || !isword((unsigned char)src[i - 1]))
            && (i + m == n || !isword((unsigned char)src[i + m]))) {
            memcpy(dst + k, rep, rl);
            k += rl;
            i += m;
        } else {
            dst[k++] = src[i++];
        }
    }
    dst[k] = '\0';
}

/* 普通子串全替换 */
static void replace_all(const char *src, char *dst, const char *pat, const char *rep)
{
    size_t n = strlen(src), m = strlen(pat), k = 0, i = 0, rl = strlen(rep);
    while (i < n) {
        if (i + m <= n && strncmp(src + i, pat, m) == 0) {
            memcpy(dst + k, rep, rl);
            k += rl;
            i += m;
        } else {
            dst[k++] = src[i++];
        }
    }
    dst[k] = '\0';
}

int main(void)
{
    int n, ch;
    if (scanf("%d", &n) != 1) return 0;
    while ((ch = getchar()) != '\n' && ch != EOF) { }

    for (int i = 0; i < n; i++) {
        if (!fgets(line, sizeof line, stdin)) break;
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        printf("%s\n", line);            /* 原样回显 */

        size_t s = 0, e = len;
        while (s < e && line[s] == ' ') s++;
        while (e > s && line[e - 1] == ' ') e--;

        size_t k = 0;                    /* 压缩连续空格 */
        for (size_t j = s; j < e; j++) {
            if (line[j] == ' ' && k > 0 && a[k - 1] == ' ') continue;
            a[k++] = line[j];
        }
        a[k] = '\0';

        k = 0;                           /* 删掉标点前的空格 */
        for (size_t j = 0; a[j]; j++) {
            if (a[j] == ' ' && a[j + 1] && !isalnum((unsigned char)a[j + 1])) continue;
            b[k++] = a[j];
        }
        b[k] = '\0';

        for (k = 0; b[k]; k++) {         /* ? -> !，除 I 外小写 */
            unsigned char u = (unsigned char)b[k];
            if (u == '?')
                b[k] = '!';
            else if (u != 'I' && u >= 'A' && u <= 'Z')
                b[k] = (char)(u - 'A' + 'a');
        }

        strcpy(c, b);
        replace_word(c, d, "can you", "\x01");
        replace_word(d, c, "could you", "\x02");
        replace_word(c, d, "I", "you");
        replace_word(d, c, "me", "you");
        replace_all(c, d, "\x01", "I can");
        replace_all(d, c, "\x02", "I could");

        printf("AI: %s\n", c);
    }
    return 0;
}
