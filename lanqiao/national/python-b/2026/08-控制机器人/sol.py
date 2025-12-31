# 蓝桥杯 2026 国赛 Python B 组 · H · 控制机器人
# 设 A（普通任务）、B（充电）、C（高耗能任务）次数分别为 a,b,c。
# 任务总数 a+c=X，高耗能 c=K，电量结余 b-c=Y，故 a=X-K，b=Y+K，c=K。
# 电量全程非负等价于：任意前缀中 B 的个数 >= C 的个数（A 不改变电量）。
# 先排 B/C 子序列：合法数目为投票数 C(b+c,c)-C(b+c,c-1)（反射原理）；
# 再把 a 个 A 插入总长度中，方案数 C(a+b+c,a)。
# 预处理阶乘与逆阶乘 O(X+Y+K)，组合数 O(1)，模 998244353。
import sys

MOD = 998244353


def main() -> None:
    data = sys.stdin.buffer.read().split()
    X, Y, K = map(int, data[:3])

    a = X - K
    b = Y + K
    c = K
    if a < 0 or b < 0 or c < 0:
        print(0)
        return

    total = a + b + c
    fac = [1] * (total + 1)
    for i in range(1, total + 1):
        fac[i] = fac[i - 1] * i % MOD
    invfac = [1] * (total + 1)
    invfac[total] = pow(fac[total], MOD - 2, MOD)
    for i in range(total, 0, -1):
        invfac[i - 1] = invfac[i] * i % MOD

    def comb(n: int, r: int) -> int:
        if r < 0 or r > n:
            return 0
        return fac[n] * invfac[r] % MOD * invfac[n - r] % MOD

    # B/C 子序列的合法方案数（投票/卡特兰型反射计数）
    ballot = (comb(b + c, c) - comb(b + c, c - 1)) % MOD
    ans = comb(total, a) * ballot % MOD
    print(ans)


if __name__ == "__main__":
    main()
