/* L2-007 家庭房产：并查集合并家庭，按人均面积排序输出 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_ID 10005

static int parent_[MAX_ID];
static char present[MAX_ID];
static long long houses[MAX_ID], area[MAX_ID];
static int people[MAX_ID], minId[MAX_ID];
static long long totH[MAX_ID], totA[MAX_ID];

static int find(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}

static void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) parent_[a] = b;
}

typedef struct {
    int minId;
    int people;
    long long houses;
    long long area;
} Family;

static Family fam[MAX_ID];

static int cmp(const void *pa, const void *pb) {
    const Family *a = (const Family *)pa;
    const Family *b = (const Family *)pb;
    long long lhs = a->area * b->people;
    long long rhs = b->area * a->people;
    if (lhs != rhs) return lhs > rhs ? -1 : 1;
    return (a->minId > b->minId) - (a->minId < b->minId);
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    for (int i = 0; i < MAX_ID; ++i) {
        parent_[i] = i;
        minId[i] = MAX_ID;
    }

    for (int i = 0; i < N; ++i) {
        int id, father, mother, k, child, h;
        long long a;
        scanf("%d %d %d %d", &id, &father, &mother, &k);
        present[id] = 1;
        if (father != -1) {
            present[father] = 1;
            unite(id, father);
        }
        if (mother != -1) {
            present[mother] = 1;
            unite(id, mother);
        }
        for (int j = 0; j < k; ++j) {
            scanf("%d", &child);
            present[child] = 1;
            unite(id, child);
        }
        scanf("%d %lld", &h, &a);
        houses[id] = h;
        area[id] = a;
    }

    for (int id = 0; id < MAX_ID; ++id) {
        if (!present[id]) continue;
        int r = find(id);
        ++people[r];
        totH[r] += houses[id];
        totA[r] += area[id];
        if (id < minId[r]) minId[r] = id;
    }

    int fc = 0;
    for (int r = 0; r < MAX_ID; ++r) {
        if (people[r] == 0) continue;
        fam[fc].minId = minId[r];
        fam[fc].people = people[r];
        fam[fc].houses = totH[r];
        fam[fc].area = totA[r];
        ++fc;
    }

    qsort(fam, (size_t)fc, sizeof(Family), cmp);

    printf("%d\n", fc);
    for (int i = 0; i < fc; ++i) {
        printf("%04d %d %.3f %.3f\n", fam[i].minId, fam[i].people,
               1.0 * (double)fam[i].houses / fam[i].people,
               1.0 * (double)fam[i].area / fam[i].people);
    }
    return 0;
}
