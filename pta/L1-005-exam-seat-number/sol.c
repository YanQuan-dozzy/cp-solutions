#include <stdio.h>
#include <string.h>

static char id[1005][20];
static int exam[1005];

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;
    for (int i = 0; i < n; i++) {
        char s[20];
        int t, e;
        scanf("%s %d %d", s, &t, &e);
        strcpy(id[t], s);
        exam[t] = e;
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int t;
        scanf("%d", &t);
        printf("%s %d\n", id[t], exam[t]);
    }
    return 0;
}
