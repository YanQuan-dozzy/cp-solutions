// 蓝桥杯 2024 国赛 研究生组 · M · 特别的数组
// 一次移除一段连续子数组后，剩余 = 前缀 + 后缀，要求两部分内部及相互之间均无重复元素。
// 双指针：枚举前缀长度 i，维护合法后缀起点 j；前缀出现重复即停止。
// 前缀新加入的值若在后缀中出现，则把后缀起点移到该出现位置之后。复杂度 O(n) 期望。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // 最长的“内部无重复”后缀起点 sufStart
    unordered_set<int> right;
    int sufStart = n;
    for (int i = n - 1; i >= 0; --i) {
        if (right.count(a[i])) break;
        right.insert(a[i]);
        sufStart = i;
    }

    unordered_set<int> preSet;
    unordered_map<int, int> sufPos;  // 后缀中各值所在下标
    int j = sufStart;
    for (int k = j; k < n; ++k) sufPos[a[k]] = k;

    int ans = 0;
    for (int i = 0; i <= n; ++i) {
        if (i > 0) {
            if (preSet.count(a[i - 1])) break;  // 前缀不再无重复
            preSet.insert(a[i - 1]);

            // 新前缀值若与后缀冲突，后缀起点后移到该位置之后
            auto it = sufPos.find(a[i - 1]);
            if (it != sufPos.end()) {
                int target = it->second;
                while (j <= target) {
                    sufPos.erase(a[j]);
                    ++j;
                }
            }
        }
        while (j <= i) {  // 后缀不能与前缀区间重叠
            sufPos.erase(a[j]);
            ++j;
        }
        ans = max(ans, i + (n - j));
    }

    cout << ans << "\n";
    return 0;
}
