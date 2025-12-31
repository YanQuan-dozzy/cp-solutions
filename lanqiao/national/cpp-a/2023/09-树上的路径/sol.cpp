// 树上的路径（17102）
// 统计所有点对 (u,v) 中，路径长度为 [l, r] 的那些路径的「长度之和」（点分治经典题）。
// 做法：点分治。对每个重心，把子树内所有点到重心的距离排序，
//       用双指针 + 前缀和统计「和 ≤ R」与「和 ≤ L-1」的贡献相减，再去掉同一子树内的重复计数。
// 复杂度：O(n log^2 n)
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;

int n;
long long lowBound, highBound, answer;
vector<int> g[MAXN];
int subtree[MAXN], maxPart[MAXN], centroid;
int componentSize;
bool removed[MAXN];

long long distBuf[MAXN], prefix[MAXN];
int distCount;

void findCentroid(int u, int parent) {
    subtree[u] = 1;
    maxPart[u] = 0;
    for (int v : g[u]) {
        if (v == parent || removed[v]) continue;
        findCentroid(v, u);
        subtree[u] += subtree[v];
        maxPart[u] = max(maxPart[u], subtree[v]);
    }
    maxPart[u] = max(maxPart[u], componentSize - subtree[u]);
    if (maxPart[u] < maxPart[centroid]) centroid = u;
}

void collectDist(int u, int parent, long long d) {
    distBuf[++distCount] = d;
    for (int v : g[u]) {
        if (v == parent || removed[v]) continue;
        collectDist(v, u, d + 1);
    }
}

// 统计「两两距离之和 ≤ bound」的贡献：Σ(dep[i] + dep[j])
long long sumPairsAtMost(long long bound) {
    if (distCount < 2) return 0;
    sort(distBuf + 1, distBuf + distCount + 1);
    for (int i = 1; i <= distCount; ++i) prefix[i] = prefix[i - 1] + distBuf[i];

    long long total = 0;
    int left = 1, right = distCount;
    while (left < right) {
        if (distBuf[left] > bound) break;
        while (left < right && distBuf[left] + distBuf[right] > bound) --right;
        if (left == right) break;
        total += (prefix[right] - prefix[left]) + distBuf[left] * (right - left);
        ++left;
    }
    return total;
}

// 以 u 为重心统计经过 u 的路径，再递归子连通块
void decompose(int u) {
    removed[u] = true;

    distCount = 0;
    collectDist(u, 0, 0);
    answer += sumPairsAtMost(highBound) - sumPairsAtMost(lowBound - 1);

    for (int v : g[u]) {
        if (removed[v]) continue;

        distCount = 0;
        collectDist(v, u, 1);
        answer -= sumPairsAtMost(highBound) - sumPairsAtMost(lowBound - 1);

        componentSize = subtree[v];
        centroid = 0;
        findCentroid(v, u);
        decompose(centroid);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> lowBound >> highBound;
    for (int i = 2; i <= n; ++i) {
        int parent;
        cin >> parent;
        g[i].push_back(parent);
        g[parent].push_back(i);
    }

    maxPart[0] = INT_MAX;
    componentSize = n;
    centroid = 0;
    findCentroid(1, 0);
    decompose(centroid);

    cout << answer << '\n';
    return 0;
}
