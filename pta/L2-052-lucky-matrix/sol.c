#include <stdio.h>

static int L, N;
static int comps[1024][4];
static int ccount = 0;
static int col[4];
static int cur[4];
static long long answer = 0;

static void gen(int idx, int remain) {
    if (idx == N - 1) {
        cur[idx] = remain;
        for (int j = 0; j < N; ++j) comps[ccount][j] = cur[j];
        ++ccount;
        return;
    }
    for (int x = 0; x <= remain; ++x) {
        cur[idx] = x;
        gen(idx + 1, remain - x);
    }
}

static void dfs(int row) {
    if (row == N - 1) {
        ++answer;
        return;
    }
    for (int c = 0; c < ccount; ++c) {
        const int *rv = comps[c];
        int valid = 1;
        for (int j = 0; j < N; ++j)
            if (col[j] + rv[j] > L) { valid = 0; break; }
        if (!valid) continue;

        for (int j = 0; j < N; ++j) col[j] += rv[j];
        dfs(row + 1);
        for (int j = 0; j < N; ++j) col[j] -= rv[j];
    }
}

int main(void) {
    if (scanf("%d %d", &L, &N) != 2) return 0;
    for (int j = 0; j < N; ++j) col[j] = 0;
    gen(0, L);
    dfs(0);
    printf("%lld\n", answer);
    return 0;
}
