#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int M, N, L, T;
    if (scanf("%d %d %d %d", &M, &N, &L, &T) != 4) return 0;

    long long total = 1LL * M * N * L;
    unsigned char *v = (unsigned char *)calloc((size_t)(total > 0 ? total : 1), 1);
    for (int k = 0; k < L; ++k)
        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j) {
                int x;
                if (scanf("%d", &x) != 1) x = 0;
                v[(1LL * k * M + i) * N + j] = (unsigned char)x;
            }

    static const int di[6] = {1, -1, 0, 0, 0, 0};
    static const int dj[6] = {0, 0, 1, -1, 0, 0};
    static const int dk[6] = {0, 0, 0, 0, 1, -1};

    int *q = (int *)malloc(sizeof(int) * (size_t)(total > 0 ? total : 1));
    long long ans = 0;

    for (long long s = 0; s < total; ++s) {
        if (!v[s]) continue;
        v[s] = 0;
        size_t head = 0, tail = 0;
        q[tail++] = (int)s;
        long long cnt = 0;
        while (head < tail) {
            int cur = q[head++];
            ++cnt;
            int j = cur % N;
            int t = cur / N;
            int i = t % M;
            int k = t / M;
            for (int d = 0; d < 6; ++d) {
                int ni = i + di[d], nj = j + dj[d], nk = k + dk[d];
                if (ni < 0 || ni >= M || nj < 0 || nj >= N || nk < 0 || nk >= L) continue;
                int nid = (int)((1LL * nk * M + ni) * N + nj);
                if (v[nid]) { v[nid] = 0; q[tail++] = nid; }
            }
        }
        if (cnt >= T) ans += cnt;
    }

    printf("%lld\n", ans);
    free(v); free(q);
    return 0;
}
