# 蓝桥杯 2023 省赛 Python B 组 · C · 松散子序列
# 子序列相邻下标差 >= 2，价值为字符价值之和（a~z 为 1~26），求最大价值。
# dp[i] = 考虑到第 i 个字符的最大价值 = max(dp[i-1], dp[i-2] + val[i])
import sys


def main():
    s = sys.stdin.buffer.read().strip().decode()
    n = len(s)
    if n == 0:
        print(0)
        return
    prev2, prev1 = 0, ord(s[0]) - ord('a') + 1      # dp[-1], dp[0]
    for i in range(1, n):
        cur = max(prev1, prev2 + ord(s[i]) - ord('a') + 1)
        prev2, prev1 = prev1, cur
    print(prev1)


if __name__ == "__main__":
    main()
