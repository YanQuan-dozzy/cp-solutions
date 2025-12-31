// 蓝桥杯 2022 国赛 C/C++ B 组 · G · 故障
// 题意：已知各故障原因先验概率与各原因引起各现象的条件概率（独立事件），
//       给定当前出现的现象集合，用贝叶斯公式求各原因的后验概率并排序输出。
// 做法：对原因 i，似然 L_i = P_i/100 · ∏_{出现的现象 j} p_ij/100
//                     · ∏_{未出现的现象 j} (1-p_ij/100)；
//       后验 = L_i / ΣL · 100。若某出现现象在该原因下概率为 0，则 L_i=0。
// 复杂度：O(N·M)，N≤40，M≤20；后验降序，同概率编号小者在前。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<int> prio(N);
    for (int i = 0; i < N; i++) cin >> prio[i];
    vector<vector<int>> p(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) cin >> p[i][j];

    int K;
    cin >> K;
    vector<bool> observed(M, false);
    for (int i = 0; i < K; i++) {
        int x;
        cin >> x;
        observed[x - 1] = true;
    }

    vector<double> L(N, 0.0);
    double total = 0.0;
    for (int i = 0; i < N; i++) {
        double lik = prio[i] / 100.0;
        for (int j = 0; j < M; j++) {
            if (observed[j]) {
                if (p[i][j] == 0) { lik = 0.0; break; }
                lik *= p[i][j] / 100.0;
            } else {
                lik *= (100.0 - p[i][j]) / 100.0;
            }
        }
        L[i] = lik;
        total += lik;
    }

    vector<pair<double, int>> res;
    for (int i = 0; i < N; i++) {
        double post = (total > 0 ? L[i] / total * 100.0 : 0.0);
        res.push_back({post, i + 1});
    }
    sort(res.begin(), res.end(), [](const pair<double, int> &a, const pair<double, int> &b) {
        if (fabs(a.first - b.first) > 1e-9) return a.first > b.first;
        return a.second < b.second;
    });

    cout << fixed << setprecision(2);
    for (auto [prob, id] : res) cout << id << " " << prob << "\n";
    return 0;
}
