# 蓝桥杯 2026 国赛 Python B 组 · B · 蓝桥大富翁
# 闭式推导：设某轮总乘积为 P，更替后第 i 人积分 = P/x_i，新总乘积
#   P' = ∏(P/x_i) = P^{n-1}。故第 k 轮后 P_k = (n!)^{(n-1)^k}。
# 由费马小定理指数模 MOD-1（n!<MOD，与 MOD 互质）。阶乘 O(n) + 两次快速幂。
import sys

MOD = 998244353
N = 2026
ROUNDS = 2026


def main() -> None:
    p0 = 1
    for i in range(1, N + 1):
        p0 = p0 * i % MOD
    exp = pow(N - 1, ROUNDS, MOD - 1)
    ans = pow(p0, exp, MOD)
    print(ans)


if __name__ == "__main__":
    main()
