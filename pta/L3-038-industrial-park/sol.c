#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* L3-038 工业园区建设 —— 窗口枚举 + 双指针求最近 t 点距离和 */

#define MAXN 200005

static int one_[MAXN], zero_[MAXN];
static int zeroPref[MAXN];
static long long winSum[MAXN], useZero[MAXN], useOne[MAXN], resBuf[MAXN];
static unsigned char needQuota[MAXN];
static char S[MAXN];

static long long nearestSum(const int *a, int L, int t, int N, long long *res)
{
    for (int p = 1; p <= N; ++p) res[p] = 0;
    if (t <= 0) return 0;

    static long long pref[MAXN];
    pref[0] = 0;
    for (int i = 0; i < L; ++i) pref[i + 1] = pref[i] + a[i];

    int l = 0, split = 0;
    for (int p = 1; p <= N; ++p) {
        while (split < L && a[split] <= p) ++split;
        while (l + t < L) {
            long long dl = a[l + t] - p, dr = a[l] - p;
            if (dl < 0) dl = -dl;
            if (dr < 0) dr = -dr;
            if (!(dl < dr)) break;
            ++l;
        }
        int r = l + t;
        int mid = split;
        if (mid < l) mid = l;
        else if (mid > r) mid = r;

        long long leftCnt = mid - l;
        long long rightCnt = r - mid;

        res[p] = (long long)p * leftCnt - (pref[mid] - pref[l])
               + (pref[r] - pref[mid]) - (long long)p * rightCnt;
    }
    return 0;
}

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        int N, M, k;
        if (scanf("%d %d %d", &N, &M, &k) != 3) return 0;
        scanf("%255s", S);

        int oneCnt = 0, zeroCnt = 0;
        zeroPref[0] = 0;
        for (int i = 1; i <= N; ++i) {
            if (S[i - 1] == '1') one_[oneCnt++] = i;
            else zero_[zeroCnt++] = i;
            zeroPref[i] = zeroPref[i - 1] + (S[i - 1] == '0');
        }

        const int maxL = N - k + 1;
        const int half = k / 2;

        int anyQuota = 0;
        for (int p = 1; p <= N; ++p) {
            int base = p - half;
            if (base < 1) base = 1;
            else if (base > maxL) base = maxL;

            long long best = LLONG_MAX;
            int bestZeros = N + 1;

            int l0 = (base > 1 ? base - 1 : base);
            int l1 = (base < maxL ? base + 1 : base);

            for (int l = l0; l <= l1; ++l) {
                int r = l + k - 1;
                if (p < l || p > r) continue;

                long long dl = p - l;
                long long dr = r - p;

                long long sum = dl * (dl + 1) / 2 + dr * (dr + 1) / 2;
                int zeros = zeroPref[r] - zeroPref[l - 1];

                if (sum < best || (sum == best && zeros < bestZeros)) {
                    best = sum;
                    bestZeros = zeros;
                }
            }

            winSum[p] = best;
            needQuota[p] = 0;
            if (bestZeros > M) {
                needQuota[p] = 1;
                anyQuota = 1;
            }
        }

        if (!anyQuota) {
            for (int p = 1; p <= N; ++p)
                printf("%lld%c", winSum[p], p == N ? '\n' : ' ');
            continue;
        }

        const int needOne = k - M;

        for (int p = 0; p <= N; ++p) { useZero[p] = 0; useOne[p] = 0; }

        if (M > 0 && M <= zeroCnt) nearestSum(zero_, zeroCnt, M, N, useZero);
        if (needOne > 0 && needOne <= oneCnt) nearestSum(one_, oneCnt, needOne, N, useOne);

        for (int p = 1; p <= N; ++p) {
            long long ans = needQuota[p] ? useZero[p] + useOne[p] : winSum[p];
            printf("%lld%c", ans, p == N ? '\n' : ' ');
        }
    }
    return 0;
}
