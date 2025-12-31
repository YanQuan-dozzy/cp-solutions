// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · D · Fibonacci 集合
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8721 填空问题 D）
//
// 题意：集合 F 由 {1,2,3,5,8} 出发，对 x in F 不断加入 3x+2、5x+3、8x+5，求第 2020 小元素。
// 做法：小根堆 + 哈希去重，按值从小到大弹出（弹出的第 k 个就是第 k 小），
//       每弹出一个就把它的三个变换结果入堆。堆中元素值最大约 8^k 级别，
//       第 2020 小只到 k 很浅的层，long long 足够。
// 复杂度：O(2020 log 2020)。答案 412（实测输出为准，见 README）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    unordered_set<ll> vis;
    auto push = [&](ll v) {
        if (vis.insert(v).second) pq.push(v);
    };
    for (ll v : {1, 2, 3, 5, 8}) push(v);

    const int K = 2020;
    ll cur = 0;
    for (int i = 1; i <= K; ++i) {
        cur = pq.top();
        pq.pop();
        push(3 * cur + 2);
        push(5 * cur + 3);
        push(8 * cur + 5);
    }
    printf("%lld\n", cur);
    return 0;
}
