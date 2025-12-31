#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int *cur, *nxt, *pat, *rep, *failv;
static int curCap, nxtCap, patCap, repCap, failCap;

static void ensure(int **arr, int *cap, int need) {
    if (need < 1) need = 1;
    if (need <= *cap) return;
    int nc = *cap > 0 ? *cap : 16;
    while (nc < need) nc *= 2;
    int *t = (int *)realloc(*arr, (size_t)nc * sizeof(int));
    if (t == NULL) exit(1);
    *arr = t;
    *cap = nc;
}

static void read_ints(int **arr, int *cap, int cnt) {
    ensure(arr, cap, cnt);
    for (int i = 0; i < cnt; ++i) scanf("%d", &(*arr)[i]);
}

static void swap_buf(void) {
    int *t = cur; cur = nxt; nxt = t;
    int tc = curCap; curCap = nxtCap; nxtCap = tc;
}

int main(void) {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    ensure(&cur, &curCap, N);
    for (int i = 0; i < N; ++i) scanf("%d", &cur[i]);
    int curN = N;

    while (M--) {
        int type;
        if (scanf("%d", &type) != 1) break;

        if (type == 1) {
            int L1;
            scanf("%d", &L1);
            read_ints(&pat, &patCap, L1);
            int L2;
            scanf("%d", &L2);
            read_ints(&rep, &repCap, L2);

            int pos = -1;
            if (L1 <= curN && L1 > 0) {
                ensure(&failv, &failCap, L1);
                failv[0] = 0;
                for (int i = 1; i < L1; ++i) {
                    int j = failv[i - 1];
                    while (j > 0 && pat[i] != pat[j]) j = failv[j - 1];
                    if (pat[i] == pat[j]) ++j;
                    failv[i] = j;
                }
                int j = 0;
                for (int i = 0; i < curN; ++i) {
                    while (j > 0 && cur[i] != pat[j]) j = failv[j - 1];
                    if (cur[i] == pat[j]) ++j;
                    if (j == L1) { pos = i - L1 + 1; break; }
                }
            }

            if (pos != -1) {
                int newN = curN - L1 + L2;
                ensure(&nxt, &nxtCap, newN);
                if (pos > 0) memcpy(nxt, cur, sizeof(int) * (size_t)pos);
                if (L2 > 0) memcpy(nxt + pos, rep, sizeof(int) * (size_t)L2);
                int tail = curN - pos - L1;
                if (tail > 0) memcpy(nxt + pos + L2, cur + pos + L1, sizeof(int) * (size_t)tail);
                swap_buf();
                curN = newN;
                if (curN < 0) curN = 0;
            }
        } else if (type == 2) {
            int newN = curN > 0 ? 2 * curN - 1 : 0;
            ensure(&nxt, &nxtCap, newN);
            int k = 0;
            for (int i = 0; i < curN; ++i) {
                nxt[k++] = cur[i];
                if (i + 1 < curN && ((cur[i] + cur[i + 1]) % 2 == 0))
                    nxt[k++] = (cur[i] + cur[i + 1]) / 2;
            }
            swap_buf();
            curN = k;
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            int i = l - 1, j = r - 1;
            while (i < j) {
                int t = cur[i]; cur[i] = cur[j]; cur[j] = t;
                ++i; --j;
            }
        }
    }

    for (int i = 0; i < curN; ++i) {
        if (i) putchar(' ');
        printf("%d", cur[i]);
    }
    putchar('\n');
    return 0;
}
