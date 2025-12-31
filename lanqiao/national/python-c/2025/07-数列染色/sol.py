# 蓝桥杯 2025 国赛 Python C 组 · G · 数列染色
# 首尾已染黑，相邻两个黑格之间最多隔 k 个白格，求所有黑格数值和的最小值。
# dp[i] = 以 i 为最后一个黑格的最小和；前驱 j 满足 i-(k+1) ≤ j < i，
# dp[i] = a[i] + min dp[j]。单调队列维护滑动窗口最小值，O(n)。
import sys
from collections import deque


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [0] + [int(x) for x in data[2:2 + n]]

    dp = [0] * (n + 1)
    dq = deque()
    dp[1] = a[1]
    dq.append(1)

    for i in range(2, n + 1):
        while dq and dq[0] < i - (k + 1):
            dq.popleft()
        dp[i] = a[i] + dp[dq[0]]
        while dq and dp[dq[-1]] >= dp[i]:
            dq.pop()
        dq.append(i)

    print(dp[n])


if __name__ == "__main__":
    main()
