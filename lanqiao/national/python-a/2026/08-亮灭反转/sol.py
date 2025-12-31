# 蓝桥杯 2026 国赛 Python A 组 · H · 亮灭反转
# 算法：b_k 相对 b_{k-1} 灯 0 则 +1、灯 1 则 -1，故 b 序列是一条 ±1 折线，
# 不同元素个数 = 轨迹极差 + 1。设 Total(W) 为“起点可在 [0,W] 内任取、全程不出框”
# 的折线数（框宽 W 的 DP）。极差恰好为 r 的折线条数 cnt(r) 由二阶差分得到：
# cnt(r) = Total(r) - 2·Total(r-1) + Total(r-2)。答案即 cnt(m-1)。
# 复杂度：三次框宽 DP，O(n·m)，m<=45。
import sys

MOD = 998244353


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])

    def total(W):
        if W <= 0:
            return 0
        dp = [1] * (W + 1)
        for _ in range(n):
            ndp = [0] * (W + 1)
            for j in range(W + 1):
                v = dp[j]
                if j > 0:
                    ndp[j - 1] += v
                if j < W:
                    ndp[j + 1] += v
            dp = [x % MOD for x in ndp]
        return sum(dp) % MOD

    ans = (total(m - 1) - 2 * total(m - 2) + total(m - 3)) % MOD
    print(ans)


if __name__ == "__main__":
    main()
