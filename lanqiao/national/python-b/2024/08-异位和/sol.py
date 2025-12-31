# 蓝桥杯 2024 国赛 Python B 组 · H · 异位和
# 算法：记 S0 = ΣA_i。一次变换 B_i = S - A_i；递推可得闭式
#   v(k,i) = S0 * ((n-1)^k - (-1)^k) / n + A_i * (-1)^k  (mod 998244353)。
# 每次询问快速幂 O(log k)，整体 O(n + Q log k)。
import sys

MOD = 998244353


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    q = int(data[1 + n])
    s0 = sum(a) % MOD
    inv_n = pow(n, MOD - 2, MOD)

    out = []
    idx = 2 + n
    for _ in range(q):
        k = int(data[idx])
        x = int(data[idx + 1])
        idx += 2
        coef = (pow(n - 1, k, MOD) - pow(-1, k, MOD)) % MOD
        v = s0 * coef % MOD * inv_n % MOD
        sign = 1 if k % 2 == 0 else MOD - 1
        v = (v + a[x - 1] * sign) % MOD
        out.append(str(v))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
