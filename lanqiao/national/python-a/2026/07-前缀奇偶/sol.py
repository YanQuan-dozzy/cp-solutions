# 蓝桥杯 2026 国赛 Python A 组 · G · 前缀奇偶
# 算法：只看奇偶性。奇数任务翻转前缀奇偶，偶数任务保持不变。
# 设 o 个奇数、e 个偶数；把偶数插入 o+1 个“奇数间隔”中。
# 落在偶数编号间隔（0,2,4,...）里的偶数贡献偶数前缀，奇数编号间隔不贡献。
# 类型序列数 = C(t+se-1,se-1)·C(e-t+so-1,so-1)，其中 t=k-floor(o/2)；
# 再乘 o!·e!（奇数、偶数内部可任意排列）。复杂度 O(n) 预处理阶乘。
import sys

MOD = 998244353


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    k = int(data[1])

    o = (n + 1) // 2
    e = n // 2

    fact = [1] * (n + 1)
    for i in range(1, n + 1):
        fact[i] = fact[i - 1] * i % MOD
    inv_fact = [1] * (n + 1)
    inv_fact[n] = pow(fact[n], MOD - 2, MOD)
    for i in range(n, 0, -1):
        inv_fact[i - 1] = inv_fact[i] * i % MOD

    def C(a, b):
        if b < 0 or b > a:
            return 0
        return fact[a] * inv_fact[b] % MOD * inv_fact[a - b] % MOD

    se = o // 2 + 1          # 偶数编号间隔数
    so = (o + 1) // 2       # 奇数编号间隔数
    base = o // 2
    t = k - base
    if t < 0 or t > e:
        print(0)
        return

    ways = C(t + se - 1, se - 1) * C(e - t + so - 1, so - 1) % MOD
    ans = ways * fact[o] % MOD * fact[e] % MOD
    print(ans)


if __name__ == "__main__":
    main()
