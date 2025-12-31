#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    vector<int> a;
    for (int i = 0; i < N; ++i) {
        int x;
        scanf("%d", &x);
        if (x <= M) a.push_back(x);   // 面值大于 M 的硬币不可能使用
    }
    int n = (int)a.size();
    sort(a.begin(), a.end());

    // f[i][j] = 只用 a[i..n-1] 能否凑出 j
    vector<vector<char>> f(n + 1, vector<char>(M + 1, 0));
    f[n][0] = 1;
    for (int i = n - 1; i >= 0; --i)
        for (int j = 0; j <= M; ++j)
            f[i][j] = f[i + 1][j] || (j >= a[i] && f[i + 1][j - a[i]]);

    if (!f[0][M]) { puts("No Solution"); return 0; }

    // 贪心选最小可行面值，得到字典序最小序列
    vector<int> res;
    int rem = M;
    for (int i = 0; i < n && rem > 0; ++i) {
        if (a[i] <= rem && f[i + 1][rem - a[i]]) {
            res.push_back(a[i]);
            rem -= a[i];
        }
    }

    for (size_t i = 0; i < res.size(); ++i) {
        if (i) printf(" ");
        printf("%d", res[i]);
    }
    printf("\n");
    return 0;
}
