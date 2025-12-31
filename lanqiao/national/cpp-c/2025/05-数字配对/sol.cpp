// 蓝桥杯 2025 国赛 C/C++ C 组 · E · 数字配对
// 洛谷 P12880  https://www.luogu.com.cn/problem/P12880
// 题意：最多选出多少对 (i,j)，i<j 且 a_j = a_i + 1，每个数至多使用一次。
// 做法：从左到右扫描；若前面有待配对的 x-1 就配成一对，否则把当前 x 记为待配对。
// 复杂度 O(n) 期望（哈希表）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    unordered_map<int, int> pending;
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (pending[x - 1] > 0) {
            --pending[x - 1];
            ++ans;
        } else {
            ++pending[x];
        }
    }

    cout << ans << "\n";
    return 0;
}
