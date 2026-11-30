/*
 * Image Segmentation (graph partition)  --  Felzenszwalb-Huttenlocher style
 *
 * Idea: Kruskal + Union-Find.
 *   - Sort all edges by weight ascending.
 *   - Each vertex starts as its own component.
 *     For a component C we track:  H(C) = max edge weight of its MST + c/|C|
 *     i.e. H(C) = Int(C) + c/|C| where Int(C) is the MST's max edge (0 for singletons).
 *   - Process edge (u,v,w).  If find(u)!=find(v) and
 *         w <= min( H(Cu), H(Cv) ),
 *     merge them:  Int(new) = max(Int(Cu), Int(Cv), w),  |new| = |Cu|+|Cv|.
 *     Otherwise the edge is rejected forever (the predicate is "difference > confidence"),
 *     so processing edges in ascending order is exactly the greedy that produces
 *     the segmentation described in the problem statement.
 *
 * Correctness note: because every vertex has <= 8 neighbours, |E| <= 4*Nv,
 * so sorting + UF runs in O(Nv log Nv) which is trivially fast for Nv <= 1000.
 *
 * Output: for each component, vertices in increasing order on one line,
 *         components ordered by their smallest vertex.
 */
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge { int u, v, w; };

int parent_[1005], sz_[1005];
double conf_[1005];      // H(C) = Int(C) + c/|C|
int    maxw_[1005];      // Int(C): max edge weight inside the MST of C
double C_;

int find(int x) {
    while (parent_[x] != x) { parent_[x] = parent_[parent_[x]]; x = parent_[x]; }
    return x;
}

int main() {
    int nv, ne;
    if (scanf("%d %d %lf", &nv, &ne, &C_) != 3) return 0;

    vector<Edge> es(ne);
    for (auto &e : es) scanf("%d %d %d", &e.u, &e.v, &e.w);

    sort(es.begin(), es.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });

    for (int i = 0; i < nv; ++i) {
        parent_[i] = i; sz_[i] = 1;
        maxw_[i] = 0;
        conf_[i] = C_;          // c / 1
    }

    for (const Edge &e : es) {
        int a = find(e.u), b = find(e.v);
        if (a == b) continue;
        // Merge iff  w  <=  min( H(Ca), H(Cb) )   (complement of D > H)
        if ((double)e.w <= min(conf_[a], conf_[b])) {
            if (sz_[a] < sz_[b]) swap(a, b);       // union by size: attach smaller (b) under a
            parent_[b] = a;
            sz_[a] += sz_[b];
            maxw_[a] = max({ maxw_[a], maxw_[b], e.w });
            conf_[a] = maxw_[a] + C_ / sz_[a];
        }
    }

    // group vertices by root.  NOTE: the root id is arbitrary under union-by-size,
    // so components must be re-ordered by their SMALLEST vertex before printing.
    vector<vector<int>> comp(nv);
    for (int v = 0; v < nv; ++v) comp[find(v)].push_back(v);   // increasing v naturally

    vector<vector<int>*> blocks;
    for (int r = 0; r < nv; ++r)
        if (parent_[r] == r) blocks.push_back(&comp[r]);
    sort(blocks.begin(), blocks.end(),
         [](const vector<int> *a, const vector<int> *b) { return (*a)[0] < (*b)[0]; });

    for (const vector<int> *c : blocks) {
        for (size_t i = 0; i < c->size(); ++i) {
            if (i) putchar(' ');
            printf("%d", (*c)[i]);
        }
        putchar('\n');
    }
    return 0;
}
