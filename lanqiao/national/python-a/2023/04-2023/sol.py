# 蓝桥杯 2023 国赛 Python A 组 · D · 2023
# 算法：组合计数 + 二项式反演。
# 设 f(i) 为“至少放定 i 个 2023 块”的串数：把 i 个块各占 4 位看作 i 个单元，
# 与剩余 n-4i 个自由字符排成 n-3i 个对象，选 i 个位置放块 -> C(n-3i, i)，
# 自由字符每位 0~9 -> 10^(n-4i)。
# 恰好 m 个由反演得到 g(m) = Σ_{i=m}^{⌊n/4⌋} (-1)^(i-m) C(i,m) f(i)。
# 复杂度 O(n) 预处理阶乘/逆元 + O(n/4) 求和；模数 998244353。
import sys

MOD = 998244353


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])

    size = n
    fact = [1] * (size + 1)
    for i in range(1, size + 1):
        fact[i] = fact[i - 1] * i % MOD
    inv_fact = [1] * (size + 1)
    inv_fact[size] = pow(fact[size], MOD - 2, MOD)
    for i in range(size, 0, -1):
        inv_fact[i - 1] = inv_fact[i] * i % MOD

    def comb(a: int, b: int) -> int:
        if a < 0 or b < 0 or a < b:
            return 0
        return fact[a] * inv_fact[b] % MOD * inv_fact[a - b] % MOD

    pow10 = [1] * (n + 1)
    for i in range(1, n + 1):
        pow10[i] = pow10[i - 1] * 10 % MOD

    ans = 0
    for i in range(m, n // 4 + 1):
        f = comb(n - 3 * i, i) * pow10[n - 4 * i] % MOD
        term = comb(i, m) * f % MOD
        if (i - m) & 1:
            ans = (ans - term) % MOD
        else:
            ans = (ans + term) % MOD

    print(ans % MOD)


if __name__ == "__main__":
    main()
