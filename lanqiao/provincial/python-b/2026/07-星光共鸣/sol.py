# 蓝桥杯 2026 省赛 Python B 组 · G · 星光共鸣
# 算法：按位置 DP，状态为「已结算的共鸣数（对 K 截断）」与「当前连续 1 的长度（截断到 R*）」；复杂度 O(N*K*R*)
import sys

MOD = 10 ** 9 + 7


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); k = int(data[1])

    if k <= 0:
        sys.stdout.write(str(pow(2, n, MOD)) + "\n")
        return

    # 长度 r 的连续 1 段贡献 r(r+1)/2，达到 K 后即可视为「已达标」
    rstar = 0
    while rstar * (rstar + 1) // 2 < k:
        rstar += 1
    tri = [i * (i + 1) // 2 for i in range(rstar + 1)]

    # dp[r][s]：当前末尾连续 1 的长度为 r（截断到 rstar），已结算共鸣数为 s（截断到 k）
    dp = [[0] * (k + 1) for _ in range(rstar + 1)]
    dp[0][0] = 1
    for _ in range(n):
        nd = [[0] * (k + 1) for _ in range(rstar + 1)]
        zero = nd[0]
        for r in range(rstar + 1):
            row = dp[r]
            nr = r + 1 if r < rstar else rstar
            one = nd[nr]
            add = tri[r]
            for s in range(k + 1):
                v = row[s]
                if not v:
                    continue
                ns = s + add
                if ns > k:
                    ns = k
                zero[ns] = (zero[ns] + v) % MOD     # 该位填 0：结算当前段
                one[s] = (one[s] + v) % MOD         # 该位填 1：延长当前段
        dp = nd

    ans = 0
    for r in range(rstar + 1):
        row = dp[r]
        for s in range(k + 1):
            if row[s] and (s + tri[r] >= k):
                ans = (ans + row[s]) % MOD
    sys.stdout.write(str(ans) + "\n")


if __name__ == "__main__":
    main()
