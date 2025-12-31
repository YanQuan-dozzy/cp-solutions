#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *teams = (int *)malloc(sizeof(int) * (size_t)n);
    int maxTeams = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &teams[i]);
        if (teams[i] > maxTeams) maxTeams = teams[i];
    }

    int *ans = (int *)malloc(sizeof(int) * (size_t)n * (size_t)maxTeams * 10 + 1);
    int *len = (int *)calloc((size_t)n, sizeof(int));

    int seat = 0;
    int lastSchool = -1;
    size_t stride = (size_t)maxTeams * 10;

    for (int team = 0; team < maxTeams; ++team) {
        for (int player = 0; player < 10; ++player) {
            for (int school = 0; school < n; ++school) {
                if (teams[school] <= team) continue;
                if (lastSchool == school)
                    seat += 2;
                else
                    ++seat;
                ans[(size_t)school * stride + (size_t)len[school]] = seat;
                len[school]++;
                lastSchool = school;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        printf("#%d\n", i + 1);
        for (int j = 0; j < len[i]; ++j) {
            if (j % 10 != 0) putchar(' ');
            printf("%d", ans[(size_t)i * stride + (size_t)j]);
            if (j % 10 == 9) putchar('\n');
        }
    }
    free(teams);
    free(ans);
    free(len);
    return 0;
}
