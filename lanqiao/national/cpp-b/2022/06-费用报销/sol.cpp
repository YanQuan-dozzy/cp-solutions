// 蓝桥杯 2022 国赛 C/C++ B 组 · F · 费用报销
// 题意：N 张票据（日期、面值），任选子集使任意两张日期差 ≥ K 天，总面值 ≤ M，求最大总面值。
// 做法：日期换算成当年第几天（平年），按日期排序；对每张票据找前面日期 ≤ 当天-K 的最后一张 prev。
//       0/1 背包 DP：dp[i][j] = 前 i 张票据、花费不超过 j 时的最大面值；
//       不选 i：dp[i-1][j]；选 i：dp[prev[i]][j-v_i]+v_i。
// 复杂度：O(N·M)，N≤1000，M≤5000；日期不跨年（12 月底与 1 月初互不影响）。
#include <bits/stdc++.h>
using namespace std;

const int MON[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

struct Ticket {
    int day, v;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    cin >> N >> M >> K;

    vector<Ticket> t(N);
    for (int i = 0; i < N; i++) {
        int m, d, v;
        cin >> m >> d >> v;
        int day = 0;
        for (int k = 1; k < m; k++) day += MON[k];
        day += d;
        t[i] = {day, v};
    }

    sort(t.begin(), t.end(), [](const Ticket &a, const Ticket &b) {
        return a.day < b.day;
    });

    vector<int> prev(N, -1);
    for (int i = 0; i < N; i++) {
        for (int j = i - 1; j >= 0; j--) {
            if (t[j].day <= t[i].day - K) { prev[i] = j; break; }
        }
    }

    // dp[j]：当前已处理票据中、花费不超过 j 的最大面值（滚动第一维）
    vector<vector<int>> dp(N + 1, vector<int>(M + 1, 0));
    for (int i = 1; i <= N; i++) {
        for (int j = 0; j <= M; j++) {
            dp[i][j] = dp[i - 1][j]; // 不选第 i 张
            if (t[i - 1].v <= j) {
                int p = prev[i - 1];
                int base = (p == -1 ? 0 : dp[p + 1][j - t[i - 1].v]);
                dp[i][j] = max(dp[i][j], base + t[i - 1].v);
            }
        }
    }
    cout << dp[N][M] << "\n";
    return 0;
}
