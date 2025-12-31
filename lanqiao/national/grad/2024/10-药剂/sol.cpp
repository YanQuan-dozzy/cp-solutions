// 蓝桥杯 2024 国赛 研究生组 · J · 药剂
// 每次等概率选两瓶合并，新值各 1/2 取 x+y 或 x·y。样例反推：输出等于所有合并历史
// （选瓶序列 × 每步加减/相乘选择）末值之和。
// 本实现为暴力枚举：枚举第一步所有瓶对，对 +、× 两种结果分别递归合并剩余试剂。
// 仅适合 N 很小的部分数据；N≤3000 需要可聚合的 DP 状态，尚未推出。
#include <bits/stdc++.h>
using namespace std;

long long MO;

long long dfs(vector<long long> arr) {
    int m = (int)arr.size();
    if (m == 1) return arr[0] % MO;

    long long tot = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = i + 1; j < m; ++j) {
            vector<long long> rest;
            for (int k = 0; k < m; ++k)
                if (k != i && k != j) rest.push_back(arr[k]);

            long long sum = (arr[i] + arr[j]) % MO;
            long long prod = arr[i] * arr[j] % MO;

            vector<long long> b1 = rest; b1.push_back(sum);
            vector<long long> b2 = rest; b2.push_back(prod);
            tot = (tot + dfs(b1)) % MO;
            tot = (tot + dfs(b2)) % MO;
        }
    }
    return tot;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> MO;
    vector<long long> a(n);
    for (auto &x : a) { cin >> x; x %= MO; }

    cout << dfs(a) << "\n";
    return 0;
}
