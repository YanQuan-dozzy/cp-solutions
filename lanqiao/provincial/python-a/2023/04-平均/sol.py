# 蓝桥杯 2023 省赛 Python A 组 · D · 平均
# 算法：每种数字至多保留 n/10 个，多出来的必须改掉；把每种数字的代价升序排序，
#       改掉代价最小的 (cnt - n/10) 个，求和即答案；复杂度 O(n log n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    keep = n // 10
    cost = [[] for _ in range(10)]
    for i in range(n):
        v = int(data[1 + 2 * i])
        b = int(data[2 + 2 * i])
        cost[v].append(b)

    ans = 0
    for v in range(10):
        c = cost[v]
        c.sort()
        for i in range(len(c) - keep):      # 多出来的个数，挑代价最小的改
            ans += c[i]
    print(ans)


if __name__ == "__main__":
    main()
