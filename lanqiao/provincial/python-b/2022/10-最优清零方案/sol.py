# 蓝桥杯 2022 省赛 Python B 组 · J · 最优清零方案
# 算法：设第 i 位被 K 区间覆盖 c_i 次，则总操作数 = sum(A) - (K-1)*区间数；从左到右贪心开尽量多的区间，
#       每次可开的个数 = 该窗口内剩余容量的最小值（单调队列维护）；复杂度 O(n)
import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [int(x) for x in data[2:2 + n]]
    total = sum(a)

    # 记 S 为已开区间总数（前缀和）。处理位置 i 时，窗口内位置 p 的剩余容量
    #   R_p = a_p - (S(i-1) - S(p-K)) = (a_p + S(p-K)) - S(i-1)
    # 所以窗口最小剩余容量 = min(a_p + S(p-K)) - S(i-1)，用单调队列维护这个最小值。
    dq = deque()
    for p in range(0, min(k - 1, n)):       # p-K < 0 时 S(p-K) = 0
        v = a[p]
        while dq and dq[-1][1] >= v:
            dq.pop()
        dq.append((p, v))

    s = 0
    i = 0
    while i + k - 1 < n:                    # 区间必须完整落在数组内
        while dq and dq[0][0] < i:
            dq.popleft()
        v = a[i + k - 1] + s                # 新进窗口的位置 p = i+K-1，S(p-K) = S(i-1) = s
        while dq and dq[-1][1] >= v:
            dq.pop()
        dq.append((i + k - 1, v))
        add = dq[0][1] - s                  # 窗口内最小的剩余容量
        if add > 0:
            s += add
        i += 1

    print(total - (k - 1) * s)


if __name__ == "__main__":
    main()
