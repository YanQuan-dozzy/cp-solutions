// 蓝桥杯 2025 国赛 C/C++ A 组 · I · 游戏
// 【存疑 · 占位代码，未拿到满分解法】公开渠道未检索到标准题解。
// 占位推测式：最少加边数 = (n-1) - 最长递增子序列长度；该式已被暴力真值推翻：
//   n=5 排列 3 4 1 2 暴力代价 1，公式给 2；4 3 2 1 暴力代价 2，公式给 3。
// 暴力范围：n=3/4/5/6 全排列（2+6+24+120）枚举加边子集 + BFS，另测 n=7 代表排列。
// 逆序对/循环数/LIS/LDS/逆排列下降数/位移量/前缀组件数/旋转分区块数均未全量拟合。
// 复杂度 O(n log n)；正式评测前必须以官方标准解法替换本占位实现。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> tails;
    for (int i = 1; i <= n - 1; ++i) {
        int x;
        cin >> x;
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    int lis = tails.size();
    cout << (n - 1 - lis) << '\n';
    return 0;
}
