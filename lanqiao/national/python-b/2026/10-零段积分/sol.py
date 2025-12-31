# 蓝桥杯 2026 国赛 Python B 组 · J · 零段积分
# 期望线性性：l_i·l_{i+1} 等价于从相邻两个零段各选一个 0 的方案数，
# 答案 = Σ_{i<j} P(i,j)，其中 P(i,j) 为位置 i,j 恰好位于相邻零段的概率。
# 设 x=P/Q（为 1 的概率），y=1-x（为 0 的概率），长度 len=j-i+1 时
#   f_len = Σ_{b=1}^{len-2} (len-b-1) x^b y^{len-b}，
#   g_len = Σ_{b=1}^{len-2} x^b y^{len-b}，
# 递推：f_len = x^{len-2} y^2 + y(f_{len-1}+g_{len-1})，
#       g_len = x^{len-2} y^2 + y g_{len-1}，
# 答案 = Σ_{len=3}^N (N-len+1) f_len。O(N)，模 1e9+7。
import sys

MOD = 10**9 + 7


def main() -> None:
    data = sys.stdin.buffer.read().split()
    N, P, Q = map(int, data[:3])

    if N < 3:
        print(0)
        return

    x = P * pow(Q, MOD - 2, MOD) % MOD
    y = (1 - x) % MOD

    # len = 3：f_3 = g_3 = x·y^2
    f = x * y % MOD * y % MOD
    g = f
    xk = x  # x^{len-2}，len=3 时为 x^1
    ans = (N - 2) * f % MOD

    for length in range(4, N + 1):
        xk = xk * x % MOD  # x^{length-2}
        term = xk * y % MOD * y % MOD
        nf = (term + y * (f + g)) % MOD
        ng = (term + y * g) % MOD
        f, g = nf, ng
        ans = (ans + (N - length + 1) * f) % MOD

    print(ans)


if __name__ == "__main__":
    main()
