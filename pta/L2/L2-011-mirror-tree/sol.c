/* L2-011 玩转二叉树：中序 + 先序建树，镜像层序（先右后左）输出 */
#include <stdio.h>
#include <stdlib.h>

static int n;
static int ino[35], pre[35];
static int *lc, *rc;
static int maxV;

/* 简易开放寻址哈希：值 -> 中序下标 */
static int *hk, *hv, hcap;

static void hinit(int cap) {
    hcap = 1;
    while (hcap < cap * 2) hcap <<= 1;
    hk = (int *)malloc(sizeof(int) * (size_t)hcap);
    hv = (int *)malloc(sizeof(int) * (size_t)hcap);
    for (int i = 0; i < hcap; ++i) hk[i] = -1;
}

static unsigned hashInt(int x) {
    unsigned u = (unsigned)x;
    u ^= u >> 16;
    u *= 0x7feb352du;
    u ^= u >> 15;
    return u;
}

static void hput(int key, int val) {
    unsigned h = hashInt(key) & (unsigned)(hcap - 1);
    while (hk[h] != -1 && hk[h] != key) h = (h + 1) & (unsigned)(hcap - 1);
    hk[h] = key;
    hv[h] = val;
}

static int hget(int key) {
    unsigned h = hashInt(key) & (unsigned)(hcap - 1);
    while (hk[h] != -1) {
        if (hk[h] == key) return hv[h];
        h = (h + 1) & (unsigned)(hcap - 1);
    }
    return -1;
}

static int build(int preL, int preR, int inL, int inR) {
    if (preL > preR) return -1;
    int root = pre[preL];
    int mid = hget(root);
    int leftSize = mid - inL;
    lc[root] = build(preL + 1, preL + leftSize, inL, mid - 1);
    rc[root] = build(preL + leftSize + 1, preR, mid + 1, inR);
    return root;
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &ino[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &pre[i]);

    maxV = 0;
    for (int i = 0; i < n; ++i)
        if (ino[i] > maxV) maxV = ino[i];

    lc = (int *)malloc(sizeof(int) * (size_t)(maxV + 1));
    rc = (int *)malloc(sizeof(int) * (size_t)(maxV + 1));
    for (int i = 0; i <= maxV; ++i) lc[i] = rc[i] = -1;

    hinit(n > 0 ? n : 1);
    for (int i = 0; i < n; ++i) hput(ino[i], i);

    int root = build(0, n - 1, 0, n - 1);

    int *q = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int qh = 0, qt = 0;
    q[qt++] = root;
    int first = 1;
    while (qh < qt) {
        int u = q[qh++];
        if (!first) printf(" ");
        first = 0;
        printf("%d", u);
        if (rc[u] != -1) q[qt++] = rc[u];
        if (lc[u] != -1) q[qt++] = lc[u];
    }
    printf("\n");
    return 0;
}
