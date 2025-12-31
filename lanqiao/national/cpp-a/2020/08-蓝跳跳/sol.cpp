#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const long long MOD = 20201114;
int k, p;
long long L;
int M;
vector<pair<int, long long>> non_zero_c; // 记录多项式中系数不为 0 的项

// 核心函数：多项式乘法与取模
vector<long long> multiply(const vector<long long>& A, const vector<long long>& B) {
    // 使用 unsigned long long 延迟取模，避免内层循环 % 运算拖慢速度
    vector<unsigned long long> R(2 * M, 0);
    
    for (int i = 0; i < M; ++i) {
        if (!A[i]) continue;
        unsigned long long Ai = A[i];
        for (int j = 0; j < M; ++j) {
            R[i + j] += Ai * B[j];
            // Ai * B[j] 最大为 4*10^14，累加 2000 次最大为 8*10^17
            // 远小于 unsigned long long 的上限 1.8*10^19，绝对不会溢出！
        }
    }
    
    // 累加完后再统一取模
    vector<long long> R_final(2 * M);
    for (int i = 0; i < 2 * M; ++i) {
        R_final[i] = R[i] % MOD;
    }

    // 利用特征多项式 P(x) = 0 进行降次取模
    for (int i = 2 * M - 2; i >= M; --i) {
        if (!R_final[i]) continue;
        // 只有 7 个非零项，O(7) 极速降次
        for (auto& term : non_zero_c) {
            int j = term.first;
            long long coef = term.second;
            R_final[i - j] = (R_final[i - j] + R_final[i] * coef) % MOD;
        }
    }
    R_final.resize(M);
    return R_final;
}

// 多项式快速幂
vector<long long> power(long long exp) {
    vector<long long> res(M, 0);
    res[0] = 1; // 结果初始化为 1 (多项式 x^0)
    vector<long long> base(M, 0);
    base[1] = 1; // 底数初始化为 x
    
    while (exp > 0) {
        if (exp % 2 == 1) res = multiply(res, base);
        base = multiply(base, base);
        exp /= 2;
    }
    return res;
}

int main() {
    // 极速 I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    if (!(cin >> k >> p >> L)) return 0;

    M = k + p + 1; // 递推阶数

    // 1. 预处理块组合数 C[w]
    vector<long long> C(k + p, 0);
    for (int w = 1; w < k + p; ++w) {
        if (w < p) C[w] = (C[w] + 1) % MOD;
        long long min_x = max((long long)p, (long long)w - p + 1);
        long long max_x = min((long long)k, (long long)w - 1);
        if (min_x <= max_x) {
            C[w] = (C[w] + (max_x - min_x + 1)) % MOD;
        }
    }

    // 对于很小的 L，直接 O(M) 跑基础 DP 输出即可，无需搞多项式
    long long calc_len = (L <= 2 * M) ? L : 2 * M;
    vector<long long> F(calc_len + 1, 0);
    F[0] = 1;
    for (int i = 1; i <= calc_len; ++i) {
        for (int w = 1; w < k + p; ++w) {
            if (i - w >= 0) {
                F[i] = (F[i] + C[w] * F[i - w]) % MOD;
            }
        }
    }

    // 获取答案的公式函数：Ans = F[L] + sum(F[L-x])
    auto get_ans = [&](long long idx) {
        long long ans = F[idx];
        for (int x = p; x <= k; ++x) {
            if (idx - x >= 0) ans = (ans + F[idx - x]) % MOD;
        }
        return ans;
    };

    if (L <= 2 * M) {
        cout << get_ans(L) << "\n";
        return 0;
    }

    // 2. 提取特征多项式系数 (7 项)
    vector<long long> c(M + 1, 0);
    auto add_c = [&](int idx, long long val) {
        c[idx] = (c[idx] + val % MOD + MOD) % MOD;
    };
    add_c(1, 3);
    add_c(2, -2);
    add_c(p, -1);
    add_c(p + 1, 2);
    add_c(2 * p, -1);
    add_c(k + 2, -1);
    add_c(k + p + 1, 1);

    // 提取出不为 0 的项，加速后续降次过程
    for (int i = 1; i <= M; ++i) {
        if (c[i] > 0) non_zero_c.push_back({i, c[i]});
    }

    // 3. 构建多项式 R(x) = x^{L-k} mod P(x)
    vector<long long> R = power(L - k);
    
    // 构建初始累加算子多项式 Init(x) = x^k + sum_{j=p}^k x^{k-j}
    vector<long long> Init(M, 0);
    Init[k] = 1;
    for (int j = p; j <= k; ++j) {
        Init[k - j] = (Init[k - j] + 1) % MOD;
    }

    // 4. 将 R(x) 与 Init(x) 结合
    vector<long long> Final = multiply(R, Init);

    // 5. 算出最终线性组合的结果
    long long final_ans = 0;
    for (int i = 0; i < M; ++i) {
        final_ans = (final_ans + Final[i] * F[i]) % MOD;
    }

    cout << final_ans << "\n";
    return 0;
}
