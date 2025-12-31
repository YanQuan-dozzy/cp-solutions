// 宗门大比（21221）
// 排在 k 位的人要拿到第一，需要先看清排名规则：数值大者优先，数值相同则下标小的优先。
// 凡是「严格强于 k」的人都排在前面，初始名次记为 1。
// 对每个这样的人，可以花若干代价把他「买」到 k 后面：代价 = 两者数值差（下标更小还要 +1）。
// 手上有 m 点预算，按代价从小到大买，买掉一个名次就前进一位。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    --k;                                  // 转成 0 基

    vector<int> score(n);
    int maximum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> score[i];
        maximum = max(maximum, score[i]);
    }

    int rank = 1;                         // k 号当前的名次
    vector<int> cost;                     // 把某人买下去需要的代价
    for (int i = 0; i < n; ++i) {
        if (i == k) continue;
        bool stronger = score[i] > score[k] || (score[i] == score[k] && i < k);
        if (!stronger) continue;
        ++rank;
        if (score[i] < maximum)           // 满分选手买不动
            cost.push_back(score[i] - score[k] + (i < k ? 1 : 0));
    }

    sort(cost.begin(), cost.end());
    for (int c : cost) {
        if (m < c) break;
        m -= c;
        --rank;
    }
    cout << rank << '\n';
    return 0;
}
