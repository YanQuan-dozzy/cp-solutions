# 蓝桥杯 2023 省赛 Python A 组 · H · 奇怪的数
# 算法：奇数位只能取 {1,3,5,7,9}、偶数位只能取 {0,2,4,6,8}，每个数的状态用「最后 4 位数」表示（5^4 = 625 种），
#       逐位转移时要求「前 4 位和 + 新位 ≤ m」；m ≥ 43 时任何 5 连位之和都不超过 43，答案直接是 5^n；
#       复杂度 O(625·5·n)
import sys

MOD = 998244353
ODD = (1, 3, 5, 7, 9)
EVEN = (0, 2, 4, 6, 8)


def phase_tables(p):
    """p 为当前位的奇偶（1=奇数位）。返回每个状态 4 位数字和、末 4 位状态左移一位的下标基数、新位可选数字"""
    cls = (ODD if p else EVEN, EVEN if p else ODD, ODD if p else EVEN, EVEN if p else ODD)
    sum4 = [0] * 625
    base = [0] * 625
    for st in range(625):
        d0, r = divmod(st, 125)
        d1, r = divmod(r, 25)
        d2, d3 = divmod(r, 5)
        sum4[st] = cls[0][d0] + cls[1][d1] + cls[2][d2] + cls[3][d3]
        base[st] = ((d1 * 5 + d2) * 5 + d3) * 5
    return sum4, base, (ODD if p else EVEN)


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])

    if n < 5 or m >= 43:            # 没有 5 连位，或 5 连位之和最大也只有 43
        print(pow(5, n, MOD))
        return

    dp = [1] * 625                  # 前 4 位：奇、偶、奇、偶，任意组合都还没有 5 连位可校验
    tables = {0: phase_tables(0), 1: phase_tables(1)}
    for pos in range(5, n + 1):
        sum4, base, newc = tables[pos & 1]
        ndp = [0] * 625
        for st in range(625):
            v = dp[st]
            if v == 0:
                continue
            lim = m - sum4[st]
            if lim < 0:
                continue
            b = base[st]
            for e in range(5):
                if newc[e] > lim:
                    break
                ndp[b + e] = (ndp[b + e] + v) % MOD
        dp = ndp

    print(sum(dp) % MOD)


if __name__ == "__main__":
    main()
