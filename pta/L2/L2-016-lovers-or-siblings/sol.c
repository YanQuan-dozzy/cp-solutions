/* L2-016 愿天下有情人都是失散多年的兄妹：五代以内共同祖先判定 */
#include <stdio.h>

#define MAXID 100000

static int dad[MAXID], mom[MAXID];
static char sex[MAXID], sexSet[MAXID];
static int stamp[MAXID];
static int share;
static int curgen;

static void collect(int x, int depth, int g, int other) {
    if (x < 0 || x >= MAXID || depth > 4) return;
    if (stamp[x] == g) return;
    if (other > 0 && stamp[x] == other) {
        share = 1;
        return;
    }
    stamp[x] = g;
    if (dad[x] != -1) collect(dad[x], depth + 1, g, other);
    if (mom[x] != -1) collect(mom[x], depth + 1, g, other);
}

int main(void) {
    for (int i = 0; i < MAXID; ++i) {
        dad[i] = -1;
        mom[i] = -1;
    }

    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        int id, f, m;
        char g;
        scanf("%d %c %d %d", &id, &g, &f, &m);
        sex[id] = g;
        sexSet[id] = 1;
        dad[id] = f;
        mom[id] = m;
        if (f != -1 && !sexSet[f]) {
            sex[f] = 'M';
            sexSet[f] = 1;
        }
        if (m != -1 && !sexSet[m]) {
            sex[m] = 'F';
            sexSet[m] = 1;
        }
    }

    int k;
    scanf("%d", &k);
    while (k--) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (sex[a] == sex[b]) {
            puts("Never Mind");
            continue;
        }
        share = 0;
        curgen += 2;
        collect(a, 0, curgen, -1);
        collect(b, 0, curgen + 1, curgen);
        puts(share ? "No" : "Yes");
    }
    return 0;
}
