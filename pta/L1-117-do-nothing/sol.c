#include <stdio.h>
#include <string.h>

#define MAXID 100000

static int st[MAXID + 5];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    memset(st, 0xFF, sizeof(st));   /* 全部置 -1：未出现 */

    for (int i = 0; i < n; ++i) {
        int id, v;
        scanf("%d %d", &id, &v);
        if (id < 0 || id > MAXID) continue;
        if (v == 1) st[id] = 1;
        else if (st[id] == -1) st[id] = 0;
    }

    int first = 1;
    for (int id = 0; id <= MAXID; ++id) {
        if (st[id] == 0) {
            if (!first) putchar(' ');
            printf("%d", id);
            first = 0;
        }
    }
    if (first) fputs("NONE", stdout);
    putchar('\n');
    return 0;
}
