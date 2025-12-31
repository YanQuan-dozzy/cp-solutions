# 蓝桥杯 2026 国赛 Python A 组 · I · 课程值班
# 算法：单名助教的合法值班日期集合，只能由若干互不相邻、长度恰为 2 的连续段组成
# （不能孤立值班 => 段长 >=2；不能连续 3 天 => 段长 <=2）。
# 选 j 个互不相邻的二元段，方案数 w_j = C(n-2j+1, j)，对应多项式 F(x)=Σ w_j x^{2j}。
# m 名助教相互独立，答案即 [x^K] F(x)^m；用多项式快速幂（截断到次数 K）求解。
# 复杂度：每组询问 O(K^2 log m)，K<=800，T<=5。
import sys

MOD = 998244353


def poly_mul(a, b, K):
    res = [0] * (K + 1)
    for i, ai in enumerate(a):
        if ai == 0:
            continue
        hi = min(len(b), K - i + 1)
        for j in range(hi):
            res[i + j] = (res[i + j] + ai * b[j]) % MOD
    return res


def main():
    data = sys.stdin.buffer.read().split()
    T = int(data[0])
    pos = 1
    out = []
    for _ in range(T):
        n = int(data[pos]); m = int(data[pos + 1]); K = int(data[pos + 2])
        pos += 3

        maxj = K // 2
        # 预处理 0!..maxj! 的逆元
        fact = [1] * (maxj + 1)
        for i in range(1, maxj + 1):
            fact[i] = fact[i - 1] * i % MOD
        inv_fact = [1] * (maxj + 1)
        inv_fact[maxj] = pow(fact[maxj], MOD - 2, MOD)
        for i in range(maxj, 0, -1):
            inv_fact[i - 1] = inv_fact[i] * i % MOD

        F = [0] * (K + 1)
        for j in range(1, maxj + 1):
            Np = n - 2 * j + 1
            if j > Np:
                continue  # C(Np, j)=0
            num = 1
            for t in range(j):
                num = num * ((Np - t) % MOD) % MOD
            F[2 * j] = num * inv_fact[j] % MOD

        # F^m
        res = [1]
        base = F
        e = m
        while e:
            if e & 1:
                res = poly_mul(res, base, K)
            base = poly_mul(base, base, K)
            e >>= 1
        out.append(str(res[K] % MOD))

    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
