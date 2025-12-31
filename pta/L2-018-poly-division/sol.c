/* L2-018 多项式 A 除以 B：长除法，指数->系数用开放寻址哈希 + 大顶堆取最高次 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static long long *hk;
static double *hv;
static unsigned char *hs; /* 0 空 1 有效 2 墓碑 */
static int hcap, hlive, hused;

static long long *heapk;
static int hn, heapCap;

static unsigned long long mix64(unsigned long long x) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x;
}

static void hinit(int cap) {
    hcap = 8;
    while (hcap < cap) hcap <<= 1;
    hk = (long long *)malloc(sizeof(long long) * (size_t)hcap);
    hv = (double *)malloc(sizeof(double) * (size_t)hcap);
    hs = (unsigned char *)calloc((size_t)hcap, 1);
    hlive = hused = 0;
}

static int hprobe(long long key) {
    unsigned h = (unsigned)(mix64((unsigned long long)key) & (unsigned long long)(hcap - 1));
    int firstTomb = -1;
    for (;;) {
        if (hs[h] == 0) return firstTomb >= 0 ? firstTomb : (int)h;
        if (hs[h] == 1 && hk[h] == key) return (int)h;
        if (hs[h] == 2 && firstTomb < 0) firstTomb = (int)h;
        h = (h + 1) & (unsigned)(hcap - 1);
    }
}

static void heapPush(long long k);
static void hrehash(void);

static void hadd(long long key, double delta, int track) {
    if ((hused + 1) * 10 > hcap * 7) hrehash();
    int s = hprobe(key);
    if (hs[s] == 1) {
        hv[s] += delta;
    } else {
        if (hs[s] == 0) ++hused;
        hs[s] = 1;
        hk[s] = key;
        hv[s] = delta;
        ++hlive;
        if (track) heapPush(key);
    }
}

static double *hget(long long key) {
    int s = hprobe(key);
    return hs[s] == 1 ? &hv[s] : NULL;
}

static void hdel(long long key) {
    int s = hprobe(key);
    if (hs[s] == 1) {
        hs[s] = 2;
        --hlive;
    }
}

static void hrehash(void) {
    int oldcap = hcap;
    long long *ok = hk;
    double *ov = hv;
    unsigned char *os = hs;

    hcap <<= 1;
    hk = (long long *)malloc(sizeof(long long) * (size_t)hcap);
    hv = (double *)malloc(sizeof(double) * (size_t)hcap);
    hs = (unsigned char *)calloc((size_t)hcap, 1);
    hused = 0;
    hlive = 0;

    for (int i = 0; i < oldcap; ++i) {
        if (os[i] != 1) continue;
        int s = hprobe(ok[i]);
        hs[s] = 1;
        hk[s] = ok[i];
        hv[s] = ov[i];
        ++hused;
        ++hlive;
    }
    free(ok);
    free(ov);
    free(os);
}

static void heapPush(long long k) {
    if (hn + 1 >= heapCap) {
        heapCap = heapCap ? heapCap * 2 : 64;
        heapk = (long long *)realloc(heapk, sizeof(long long) * (size_t)heapCap);
    }
    int i = ++hn;
    heapk[i] = k;
    while (i > 1 && heapk[i] > heapk[i / 2]) {
        long long t = heapk[i];
        heapk[i] = heapk[i / 2];
        heapk[i / 2] = t;
        i /= 2;
    }
}

static long long heapTop(void) { return heapk[1]; }

static void heapPop(void) {
    heapk[1] = heapk[hn--];
    int i = 1;
    for (;;) {
        int l = i * 2, r = l + 1, m = i;
        if (l <= hn && heapk[l] > heapk[m]) m = l;
        if (r <= hn && heapk[r] > heapk[m]) m = r;
        if (m == i) break;
        long long t = heapk[i];
        heapk[i] = heapk[m];
        heapk[m] = t;
        i = m;
    }
}

typedef struct {
    long long e;
    double c;
} Term;

static int cmpDesc(const void *pa, const void *pb) {
    const Term *a = (const Term *)pa;
    const Term *b = (const Term *)pb;
    if (a->e > b->e) return -1;
    if (a->e < b->e) return 1;
    return 0;
}

static void printPoly(const Term *t, int n) {
    Term *keep = (Term *)malloc(sizeof(Term) * (size_t)(n > 0 ? n : 1));
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (fabs(t[i].c) < 0.05) continue;
        keep[k++] = t[i];
    }
    if (k == 0) {
        printf("0 0 0.0\n");
    } else {
        printf("%d", k);
        for (int i = 0; i < k; ++i) printf(" %lld %.1f", keep[i].e, keep[i].c);
        printf("\n");
    }
    free(keep);
}

int main(void) {
    int na;
    if (scanf("%d", &na) != 1) return 0;

    hinit(64);
    hn = 0;
    heapCap = 0;
    heapk = NULL;

    for (int i = 0; i < na; ++i) {
        long long e, c;
        scanf("%lld %lld", &e, &c);
        hadd(e, (double)c, 1);
    }

    int nb;
    scanf("%d", &nb);
    long long *bexp = (long long *)malloc(sizeof(long long) * (size_t)(nb > 0 ? nb : 1));
    double *bc = (double *)malloc(sizeof(double) * (size_t)(nb > 0 ? nb : 1));
    for (int i = 0; i < nb; ++i) {
        long long e, c;
        scanf("%lld %lld", &e, &c);
        bexp[i] = e;
        bc[i] = (double)c;
    }

    long long degB = bexp[0];
    double leadB = bc[0];

    Term *q = (Term *)malloc(sizeof(Term) * (size_t)(na > 0 ? na : 1));
    int qn = 0;

    while (hlive > 0) {
        while (hn > 0 && hget(heapTop()) == NULL) heapPop();
        if (hn == 0) break;
        long long e = heapTop();
        if (e < degB) break;

        double ae = *hget(e);
        double c = ae / leadB;
        long long sh = e - degB;

        if (qn > 0 && q[qn - 1].e == sh) q[qn - 1].c += c;
        else {
            q[qn].e = sh;
            q[qn].c = c;
            ++qn;
        }

        for (int j = 0; j < nb; ++j) {
            hadd(bexp[j] + sh, -c * bc[j], 1);
        }
        hdel(e);
    }

    printPoly(q, qn);

    /* 余式：所有存活键按指数降序 */
    Term *rem = (Term *)malloc(sizeof(Term) * (size_t)(hlive > 0 ? hlive : 1));
    int rn = 0;
    for (int i = 0; i < hcap; ++i) {
        if (hs[i] != 1) continue;
        rem[rn].e = hk[i];
        rem[rn].c = hv[i];
        ++rn;
    }
    qsort(rem, (size_t)rn, sizeof(Term), cmpDesc);
    printPoly(rem, rn);

    return 0;
}
