// 蓝桥杯 2024 国赛 C/C++ A 组 · C · 兔子集结
// 题意：每只兔子选最近的邻居作同伴（左右等距选左边），朝同伴方向每次跳一格，
// 两只互相靠近的兔子距离为 1 时左边停下、右边跳到其位置完成集结；求所有兔子的最终位置。
// 做法：按位置排序并保留原下标；先判定每只兔子朝左还是朝右跳。
// 相邻一对 i,i+1 若 i 朝右、i+1 朝左即为“双向奔赴”，二者集结在中点 floor((p_i+p_{i+1})/2)。
// 朝右跳的兔子终点取右侧最近双向奔赴对的终点，朝左跳的兔子取左侧最近双向奔赴对的终点。
// 复杂度 O(n log n) 排序 + O(n) 扫描；n ≤ 1e5，位置 ≤ 1e9，用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, int>> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(), a.end());

    vector<char> goRight(n, 0);
    goRight[0] = 1;          // 最左一只只能向右找同伴
    goRight[n - 1] = 0;      // 最右一只只能向左找同伴
    for (int i = 1; i < n - 1; ++i) {
        long long leftGap = a[i].first - a[i - 1].first;
        long long rightGap = a[i + 1].first - a[i].first;
        goRight[i] = (rightGap < leftGap);  // 右邻居严格更近才向右，否则向左（含等距）
    }

    vector<long long> res(n, 0);
    // 双向奔赴的相邻对：i 朝右、i+1 朝左，集结于二者中点（下取整）
    for (int i = 0; i + 1 < n; ++i) {
        if (goRight[i] && !goRight[i + 1]) {
            long long mid = (a[i].first + a[i + 1].first) / 2;
            res[i] = res[i + 1] = mid;
        }
    }
    // 朝右跳的兔子：终点继承右边最近一对的终点（从右向左填）
    for (int i = n - 1; i >= 0; --i) {
        if (res[i] == 0 && goRight[i]) res[i] = res[i + 1];
    }
    // 朝左跳的兔子：终点继承左边最近一对的终点（从左向右填）
    for (int i = 0; i < n; ++i) {
        if (res[i] == 0 && !goRight[i]) res[i] = res[i - 1];
    }

    vector<long long> ans(n);
    for (int i = 0; i < n; ++i) ans[a[i].second] = res[i];
    for (int i = 0; i < n; ++i) cout << ans[i] << " \n"[i == n - 1];
    return 0;
}
