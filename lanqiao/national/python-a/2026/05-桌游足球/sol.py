# 蓝桥杯 2026 国赛 Python A 组 · E · 桌游足球
# 算法：ballot（投票）问题，反射原理。合法顺序数 = C(N+M,N) - C(N+M,N+1)（N>=M）
# 复杂度：预处理阶乘与逆元 O(N+M)，查询 O(1)；模数 998244353 为质数
import sys

MOD = 998244353


def main():
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    M = int(data[1])

    if N < M:
        print(0)
        return

    lim = N + M
    fact = [1] * (lim + 1)
    for i in range(1, lim + 1):
        fact[i] = fact[i - 1] * i % MOD
    inv_fact = [1] * (lim + 1)
    inv_fact[lim] = pow(fact[lim], MOD - 2, MOD)
    for i in range(lim, 0, -1):
        inv_fact[i - 1] = inv_fact[i] * i % MOD

    def C(a, b):
        if b < 0 or b > a:
            return 0
        return fact[a] * inv_fact[b] % MOD * inv_fact[a - b] % MOD

    ans = (C(N + M, N) - C(N + M, N + 1)) % MOD
    print(ans)


if __name__ == "__main__":
    main()
