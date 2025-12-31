# 蓝桥杯 2024 国赛 Python A 组 · I · 数字与留言
# 算法：先用数位 DP 求出 1..x 中不含数字 2、4 的整数按模 2024 余数的计数 cnt[r]。
# 再统计有序三元组和 T、有序二元组 Q、三元全等 R，用容斥
# 全不同有序数 D = T - 3Q + 2R，组合数 = D / 6（模 1e9+7）。
# 数位 DP 逐层填表 O(位数·2·2·2024·8)，卷积 O(2024^2)。
import sys

MOD = 10**9 + 7
K = 2024
ALLOWED = (0, 1, 3, 5, 6, 7, 8, 9)


def count_residues(x: int):
    digits = [int(c) for c in str(x)]
    # table[tight][started][res]：当前前缀下各余数的个数
    table = [[[0] * K for _ in range(2)] for _ in range(2)]
    table[1][0][0] = 1
    for limit_d in digits:
        nxt = [[[0] * K for _ in range(2)] for _ in range(2)]
        for tight in (0, 1):
            for started in (0, 1):
                row = table[tight][started]
                for res, c in enumerate(row):
                    if c == 0:
                        continue
                    upper = limit_d if tight else 9
                    for d in ALLOWED:
                        if d > upper:
                            break
                        nt = 1 if tight and d == upper else 0
                        if not started and d == 0:
                            nxt[nt][0][0] = (nxt[nt][0][0] + c) % MOD
                        else:
                            nr = (res * 10 + d) % K
                            nxt[nt][1][nr] = (nxt[nt][1][nr] + c) % MOD
        table = nxt
    return [(table[0][1][r] + table[1][1][r]) % MOD for r in range(K)]


def main() -> None:
    data = sys.stdin.buffer.read().split()
    x = int(data[0])
    y = int(data[1])

    cnt = count_residues(x)

    # T：有序三元组 (a,b,c)，a+b+c ≡ y
    T = 0
    for r1 in range(K):
        if cnt[r1] == 0:
            continue
        c1 = cnt[r1]
        for r2 in range(K):
            if cnt[r2] == 0:
                continue
            r3 = (y - r1 - r2) % K
            T = (T + c1 * cnt[r2] % MOD * cnt[r3]) % MOD

    # Q：有序二元组 (u,v)，2u+v ≡ y（对应两数相等的事件）
    Q = 0
    for u in range(K):
        if cnt[u] == 0:
            continue
        v = (y - 2 * u) % K
        Q = (Q + cnt[u] * cnt[v]) % MOD

    # R：三数全等，3u ≡ y；gcd(3,2024)=1，逆元存在
    inv3 = pow(3, -1, K)
    R = cnt[(y * inv3) % K]

    distinct = (T - 3 * Q + 2 * R) % MOD
    ans = distinct * pow(6, MOD - 2, MOD) % MOD
    print(ans)


if __name__ == "__main__":
    main()
