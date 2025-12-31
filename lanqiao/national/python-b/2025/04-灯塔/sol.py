# 蓝桥杯 2025 国赛 Python B 组 · D · 灯塔
# 最终点亮的灯塔集合在路径图上必为独立集（相邻编号不能同时点亮）；
# 反过来，任意独立集都能按序列出现顺序选出，且其中每个灯塔都不会与已点亮者相邻，必能成功点亮。
# 因此答案就是：在序列中出现过的位置上，路径图的最大独立集大小。
# 标记出现位置后做一维路径 DP：dp[i] = max(dp[i-1], dp[i-2]+1)（位置 i 出现时）。
# 复杂度 O(n)，标记位用 bytearray；n, m ≤ 1e6。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    appear = bytearray(n + 1)
    for i in range(2, 2 + m):
        appear[int(data[i])] = 1

    prev2 = 0  # dp[i-2]
    prev1 = 0  # dp[i-1]
    for i in range(1, n + 1):
        cur = prev1
        if appear[i]:
            cur = max(cur, prev2 + 1)
        prev2, prev1 = prev1, cur
    print(prev1)


if __name__ == "__main__":
    main()
