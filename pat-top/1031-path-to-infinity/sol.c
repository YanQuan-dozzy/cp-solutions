#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1031: 反向 DP（从目标值倒推「哪些当前值能到目标」）。
   C 版用「U（对任意 v 成立）+ 有限表 F」两分量结构。
   表用开放寻址哈希（按状态分桶）。 */

typedef long long ll;

static const char OPCH[3] = {'*', '+', '-'};

static int n;
static ll target;
static int digit[12];
static int cPlus, cMinus, cMul;
static int full;
static int K;

static ll* U;
static char* done_;
static int* fHead;              /* 每个状态的哈希桶链头 */
static int* fNext;
static ll* fKey;
static ll* fVal;
static int* fOwner;
static int fCap, fCnt;

static int code(int mask, int p, int m, int q) {
    return mask * K + (p * (cMinus + 1) + m) * (cMul + 1) + q;
}

static void fEnsure(void) {
    if (fCnt + 2 < fCap) return;
    int nc = fCap * 2;
    fNext = realloc(fNext, sizeof(int) * nc);
    fKey = realloc(fKey, sizeof(ll) * nc);
    fVal = realloc(fVal, sizeof(ll) * nc);
    fOwner = realloc(fOwner, sizeof(int) * nc);
    for (int i = fCap; i < nc; ++i) fNext[i] = -1;
    fCap = nc;
}

/* 向状态 st 的表加 (key, delta) */
static void fAdd(int st, ll key, ll delta) {
    int h = (int)((key % 100003 + 100003) % 100003);
    for (int e = fHead[st]; e != -1; e = fNext[e]) {
        if (fOwner[e] == st && fKey[e] == key) {
            fVal[e] += delta;
            return;
        }
    }
    fEnsure();
    fKey[fCnt] = key;
    fVal[fCnt] = delta;
    fOwner[fCnt] = st;
    fNext[fCnt] = fHead[st];
    fHead[st] = fCnt;
    ++fCnt;
}

static ll fGet(int st, ll key) {
    for (int e = fHead[st]; e != -1; e = fNext[e])
        if (fOwner[e] == st && fKey[e] == key) return fVal[e];
    return 0;
}

static void solve(int mask, int p, int m, int q) {
    int id = code(mask, p, m, q);
    if (done_[id]) return;
    done_[id] = 1;
    fHead[id] = -1;

    if (p == cPlus && m == cMinus && q == cMul) {
        if (mask == full) fAdd(id, target, 1);
        return;
    }

    for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) continue;
        int nmask = mask | (1 << i);
        int d = digit[i];
        for (int o = 0; o < 3; ++o) {
            int np = p, nm = m, nq = q;
            if (o == 0) { if (q >= cMul) continue; nq = q + 1; }
            else if (o == 1) { if (p >= cPlus) continue; np = p + 1; }
            else { if (m >= cMinus) continue; nm = m + 1; }

            int cid = code(nmask, np, nm, nq);
            solve(nmask, np, nm, nq);
            U[id] += U[cid];
            for (int e = fHead[cid]; e != -1; e = fNext[e]) {
                if (fOwner[e] != cid) continue;
                ll w = fKey[e], cc = fVal[e];
                ll v;
                if (o == 0) {
                    if (d == 0) {
                        if (w == 0) U[id] += cc;
                        continue;
                    }
                    if (w % d != 0) continue;
                    v = w / d;
                } else if (o == 1) {
                    v = w - d;
                } else {
                    v = w + d;
                }
                fAdd(id, v, cc);
            }
        }
    }
}

static ll countAt(int mask, int p, int m, int q, ll v) {
    solve(mask, p, m, q);
    int id = code(mask, p, m, q);
    return U[id] + fGet(id, v);
}

static int pickItem(int mask, int val) {
    for (int i = 0; i < n; ++i)
        if (digit[i] == val && !(mask >> i & 1)) return i;
    return -1;
}

int main(void) {
    ll mm;
    if (scanf("%d %lld", &n, &mm) != 2) return 0;
    char sbuf[64], tbuf[64];
    if (scanf("%s %s", sbuf, tbuf) != 2) return 0;
    for (int i = 0; i < n; ++i) digit[i] = sbuf[i] - '0';
    for (int i = 0; i < n - 1; ++i) {
        if (tbuf[i] == '*') ++cMul;
        else if (tbuf[i] == '+') ++cPlus;
        else ++cMinus;
    }
    target = mm;
    full = (1 << n) - 1;
    K = (cPlus + 1) * (cMinus + 1) * (cMul + 1);

    int states = (1 << n) * K;
    U = calloc(states, sizeof(ll));
    done_ = calloc(states, 1);
    fHead = malloc(sizeof(int) * states);
    fCap = states * 2;
    fNext = malloc(sizeof(int) * fCap);
    fKey = malloc(sizeof(ll) * fCap);
    fVal = malloc(sizeof(ll) * fCap);
    fOwner = malloc(sizeof(int) * fCap);
    for (int i = 0; i < fCap; ++i) fNext[i] = -1;
    fCnt = 0;

    ll labeled = 0;
    for (int i = 0; i < n; ++i)
        labeled += countAt(1 << i, 0, 0, 0, (ll)digit[i]);

    int cnt[10] = {0};
    for (int i = 0; i < n; ++i) ++cnt[digit[i]];
    ll div = 1;
    for (int d = 0; d < 10; ++d)
        for (int k = 2; k <= cnt[d]; ++k) div *= k;

    ll total = labeled / div;
    if (total == 0) {
        printf("0\nImpossible\n");
        return 0;
    }

    char expr[32];
    int elen = 0;
    int mask = 0, p = 0, m2 = 0, q = 0;
    ll v = 0;

    for (int val = 0; val <= 9; ++val) {
        int it = pickItem(mask, val);
        if (it < 0) continue;
        if (countAt(1 << it, 0, 0, 0, (ll)val) > 0) {
            mask |= 1 << it;
            v = val;
            expr[elen++] = (char)('0' + val);
            break;
        }
    }

    while (elen < 2 * n - 1) {
        int op = -1;
        for (int o = 0; o < 3 && op < 0; ++o) {
            if (o == 0 && q >= cMul) continue;
            if (o == 1 && p >= cPlus) continue;
            if (o == 2 && m2 >= cMinus) continue;
            for (int val = 0; val <= 9; ++val) {
                int it = pickItem(mask, val);
                if (it < 0) continue;
                ll nv = (o == 0) ? v * val : (o == 1 ? v + val : v - val);
                if (countAt(mask | (1 << it), p + (o == 1), m2 + (o == 2), q + (o == 0), nv) > 0) {
                    op = o;
                    break;
                }
            }
        }
        expr[elen++] = OPCH[op];
        if (op == 0) ++q; else if (op == 1) ++p; else ++m2;

        for (int val = 0; val <= 9; ++val) {
            int it = pickItem(mask, val);
            if (it < 0) continue;
            ll nv = (op == 0) ? v * val : (op == 1 ? v + val : v - val);
            if (countAt(mask | (1 << it), p, m2, q, nv) > 0) {
                mask |= 1 << it;
                v = nv;
                expr[elen++] = (char)('0' + val);
                break;
            }
        }
    }
    expr[elen] = 0;

    printf("%lld\n%s\n", total, expr);
    return 0;
}
