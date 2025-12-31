#include <stdio.h>

int main(void)
{
    int n, k, s;
    if (scanf("%d %d %d", &n, &k, &s) != 3) return 0;

    static int normal_cnt[291];
    int answer = 0;

    for (int i = 0; i < n; ++i) {
        int tianti, pat;
        if (scanf("%d %d", &tianti, &pat) != 2) return 0;
        if (tianti < 175) continue;
        if (pat >= s)
            ++answer;
        else
            ++normal_cnt[tianti];
    }

    for (int score = 175; score <= 290; ++score) {
        int take = normal_cnt[score] < k ? normal_cnt[score] : k;
        answer += take;
    }

    printf("%d\n", answer);
    return 0;
}
