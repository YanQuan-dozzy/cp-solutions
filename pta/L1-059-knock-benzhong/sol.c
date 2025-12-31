#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXW 128

static char line[512];
static char *words[MAXW];

/* 判断拼音（可能带 , 或 . 结尾）是否以 "ong" 收尾 */
static int ends_ong(const char *w) {
    size_t len = strlen(w);
    if (len > 0 && (w[len - 1] == ',' || w[len - 1] == '.')) len--;
    return len >= 3 && strncmp(w + len - 3, "ong", 3) == 0;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    /* 吃掉第一行剩余内容（cin >> n 后的换行） */
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }

    for (int t = 0; t < n; t++) {
        if (!fgets(line, sizeof line, stdin)) {
            printf("Skipped\n");
            continue;
        }
        size_t L = strlen(line);
        while (L > 0 && (line[L - 1] == '\n' || line[L - 1] == '\r')) line[--L] = '\0';

        /* 按空白切分成拼音，等价于 stringstream >> */
        int wc = 0;
        char *p = line;
        while (*p) {
            while (*p && isspace((unsigned char)*p)) p++;
            if (!*p) break;
            words[wc++] = p;
            while (*p && !isspace((unsigned char)*p)) p++;
            if (*p) *p++ = '\0';
        }

        int comma = -1;
        for (int i = 0; i < wc; i++) {
            size_t lw = strlen(words[i]);
            if (lw > 0 && words[i][lw - 1] == ',') {
                comma = i;
                break;
            }
        }

        if (comma < 0 || !ends_ong(words[comma]) || !ends_ong(words[wc - 1])) {
            printf("Skipped\n");
            continue;
        }

        for (int i = 0; i < wc - 3; i++) {
            if (i > 0) putchar(' ');
            fputs(words[i], stdout);
        }
        printf(" qiao ben zhong.\n");
    }
    return 0;
}
