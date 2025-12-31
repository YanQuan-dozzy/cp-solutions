#include <stdio.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static int hat[100005];
    for (int i = 0; i < n; ++i) scanf("%d", &hat[i]);
    int k;
    scanf("%d", &k);
    while (k--) {
        int wrong = 0, right = 0;
        for (int i = 0; i < n; ++i) {
            int g;
            scanf("%d", &g);
            if (g == 0) continue;
            if (g == hat[i]) right = 1;
            else wrong = 1;
        }
        puts((!wrong && right) ? "Da Jiang!!!" : "Ai Ya");
    }
    return 0;
}
