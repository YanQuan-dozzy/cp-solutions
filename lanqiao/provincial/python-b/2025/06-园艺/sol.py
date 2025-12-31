# 蓝桥杯 2025 省赛 Python B 组 · F · 园艺
# 算法：留下的一定是某个公差 d 的等差数列中「高度严格递增的连续一段」，对每个 d 按同余类扫描求最长递增段；
#       复杂度 O(n^2)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    h = list(map(int, data[1:1 + n]))

    best = 1
    for d in range(1, n):
        if (n - 1) // d + 1 <= best:      # 公差 d 下最多只能留这么多棵，更小的公差也不必再试
            break
        for r in range(d):
            prev = -1
            cur = 0
            for i in range(r, n, d):
                hi = h[i]
                if hi > prev:
                    cur += 1
                else:
                    cur = 1
                prev = hi
                if cur > best:
                    best = cur
    print(best)


if __name__ == "__main__":
    main()
