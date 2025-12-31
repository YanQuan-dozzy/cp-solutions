// 蓝桥杯 2023 省赛 C/C++ C 组 · F · 子矩阵
//
// 题意：n×m 矩阵，求所有 a×b 子矩阵「最大值 × 最小值」之和，对 998244353 取模。
// 做法：二维滑窗最值。先对每行用单调队列求长度 b 的窗口最大值/最小值，
//       再对每列用单调队列求长度 a 的窗口最大值/最小值，得到每个 a×b 子矩阵的最大/最小值，
//       逐格相乘并取模累加。
// 复杂度：O(nm)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

// 对每行求长度为 k 的窗口最值，结果存到 out（行优先，列为 0..m-k）
static void rowSlide(const vector<int>& g, int n, int m, int k, bool wantMax, vector<int>& out) {
    int w = m - k + 1;
    out.assign((size_t)n * w, 0);
    vector<int> dq(k + 1);
    for (int i = 0; i < n; ++i) {
        int head = 0, tail = 0;
        const int* row = &g[(size_t)i * m];
        for (int j = 0; j < m; ++j) {
            while (head < tail) {
                int back = row[dq[tail - 1]];
                if (wantMax ? back <= row[j] : back >= row[j]) --tail;
                else break;
            }
            dq[tail++] = j;
            if (dq[head] <= j - k) ++head;
            if (j >= k - 1) out[(size_t)i * w + (j - k + 1)] = row[dq[head]];
        }
    }
}

int main() {
    int n, m, a, b;
    if (scanf("%d %d %d %d", &n, &m, &a, &b) != 4) return 0;
    vector<int> g((size_t)n * m);
    for (auto& x : g) scanf("%d", &x);

    vector<int> rmax, rmin;
    rowSlide(g, n, m, b, true, rmax);
    rowSlide(g, n, m, b, false, rmin);
    int w = m - b + 1;

    // 对列做滑窗：数据按行优先存储，rmax 的尺寸为 n × w
    vector<int> cmax((size_t)(n - a + 1) * w), cmin((size_t)(n - a + 1) * w);
    vector<int> dq(n + 1);
    for (int j = 0; j < w; ++j) {
        for (int pass = 0; pass < 2; ++pass) {
            const vector<int>& src = pass ? rmin : rmax;
            vector<int>& dst = pass ? cmin : cmax;
            bool wantMax = (pass == 0);
            int head = 0, tail = 0;
            for (int i = 0; i < n; ++i) {
                int v = src[(size_t)i * w + j];
                while (head < tail) {
                    int back = src[(size_t)dq[tail - 1] * w + j];
                    if (wantMax ? back <= v : back >= v) --tail;
                    else break;
                }
                dq[tail++] = i;
                if (dq[head] <= i - a) ++head;
                if (i >= a - 1) dst[(size_t)(i - a + 1) * w + j] = src[(size_t)dq[head] * w + j];
            }
        }
    }

    ll ans = 0;
    for (size_t k = 0; k < cmax.size(); ++k)
        ans = (ans + (ll)cmax[k] * cmin[k]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
