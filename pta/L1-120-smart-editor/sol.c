#include <stdio.h>
#include <string.h>

#define BUFSZ 4096

static char T[BUFSZ];

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (scanf("%4095s", T) != 1) T[0] = '\0';

    while (N--) {
        int op;
        if (scanf("%d", &op) != 1) break;

        if (op == 1) {
            char s1[64];
            scanf("%63s", s1);
            int L = (int)strlen(T), M = (int)strlen(s1);
            int pos[3], cnt = 0;
            for (int i = 0; i + M <= L && cnt < 3; ++i) {
                if (strncmp(T + i, s1, (size_t)M) == 0) pos[cnt++] = i;
            }
            if (cnt == 0) {
                puts("-1");
            } else {
                for (int k = 0; k < cnt; ++k) {
                    if (k) putchar(' ');
                    printf("%d", pos[k]);
                }
                putchar('\n');
            }
        } else if (op == 2) {
            int p;
            char s2[64];
            scanf("%d %63s", &p, s2);
            int L = (int)strlen(T), sl = (int)strlen(s2);
            memmove(T + p + sl, T + p, (size_t)(L - p) + 1);
            memcpy(T + p, s2, (size_t)sl);
            puts(T);
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            int i = l, j = r;
            while (i < j) {
                char t = T[i]; T[i] = T[j]; T[j] = t;
                ++i; --j;
            }
            puts(T);
        }
    }
    return 0;
}
