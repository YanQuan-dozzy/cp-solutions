#include <stdio.h>
#include <string.h>

/* 1034: 隐式图 BFS（±1、×N） */

#define LO (-300000)
#define HI 300000
#define SZ (HI - LO + 1)

static int dist_[SZ];
static int q[SZ];

int main(void) {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    while (K--) {
        int A, B, N;
        scanf("%d %d %d", &A, &B, &N);
        memset(dist_, -1, sizeof dist_);
        int head = 0, tail = 0;
        int s = A - LO;
        dist_[s] = 0;
        q[tail++] = s;
        while (head < tail) {
            int cur = q[head++];
            if (cur + LO == B) break;
            int vals[3];
            int cnt = 2;
            vals[0] = cur + 1;
            vals[1] = cur - 1;
            long long mul = (long long)(cur + LO) * N;
            if (mul >= LO && mul <= HI) {
                vals[2] = (int)(mul - LO);
                ++cnt;
            }
            for (int i = 0; i < cnt; ++i) {
                int nx = vals[i];
                if (nx < 0 || nx >= SZ || dist_[nx] != -1) continue;
                dist_[nx] = dist_[cur] + 1;
                q[tail++] = nx;
            }
        }
        printf("%d\n", dist_[B - LO]);
    }
    return 0;
}
