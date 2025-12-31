#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 反转 [i..j] 只影响段内的数对：段内原来有 x 个逆序对，
// 反转后段内逆序对变成 C(len,2) - x，段外的逆序对不变。
// 所以答案 = 总逆序对 - x + (C(len,2) - x)。
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);

    // 总逆序对（n ≤ 1000，直接 O(n²)）
    ll total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] > a[j]) ++total;

    // inv[i][j] = [i..j] 内部逆序对个数
    vector<vector<int>> inv(n, vector<int>(n, 0));
    {
        // greater[i][j] = #{k in [i, j-1] : a[k] > a[j]}
        vector<int> col(n);
        for (int j = 0; j < n; ++j) {
            int c = 0;
            for (int i = j - 1; i >= 0; --i) {
                if (a[i] > a[j]) ++c;
                col[i] = c;                     // col[i] = #{k in [i, j-1]: a[k] > a[j]}
            }
            for (int i = 0; i < j; ++i)
                inv[i][j] = (i + 1 <= j - 1 ? inv[i][j - 1] : 0) + col[i];
        }
    }

    bool first = true;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            int len = j - i + 1;
            ll inside = inv[i][j];
            ll ans = total - inside + ((ll)len * (len - 1) / 2 - inside);
            printf(first ? "%lld" : " %lld", ans);
            first = false;
        }
    printf("\n");
    return 0;
}
