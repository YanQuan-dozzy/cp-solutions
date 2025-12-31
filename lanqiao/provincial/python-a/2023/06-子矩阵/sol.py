# 蓝桥杯 2023 省赛 Python A 组 · F · 子矩阵
# 算法：二维滑动窗口最值。先对每行用单调队列求长度 b 的窗口最大值/最小值，
#       再对每列用单调队列求长度 a 的窗口最大值/最小值，得到每个 a×b 子矩阵的最值，
#       逐格相乘累加取模；复杂度 O(nm)
# 与 lanqiao/provincial/cpp-c/2023/06-子矩阵 同题，算法一致
import sys
from collections import deque

MOD = 998244353


def row_extreme(g, n, m, k, want_max):
    """每行长度为 k 的窗口最值，返回 n×(m-k+1) 的一维数组（行优先）"""
    w = m - k + 1
    out = [0] * (n * w)
    for i in range(n):
        base = i * m
        row = g[base:base + m]
        dq = deque()
        ob = i * w
        for j in range(m):
            v = row[j]
            if want_max:
                while dq and row[dq[-1]] <= v:
                    dq.pop()
            else:
                while dq and row[dq[-1]] >= v:
                    dq.pop()
            dq.append(j)
            if dq[0] <= j - k:
                dq.popleft()
            if j >= k - 1:
                out[ob + j - k + 1] = row[dq[0]]
    return out


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, m, a, b = data[0], data[1], data[2], data[3]
    g = data[4:4 + n * m]

    rmax = row_extreme(g, n, m, b, True)
    rmin = row_extreme(g, n, m, b, False)
    w = m - b + 1
    h = n - a + 1

    cmax = [0] * (h * w)
    cmin = [0] * (h * w)
    for j in range(w):
        for src, dst, want_max in ((rmax, cmax, True), (rmin, cmin, False)):
            dq = deque()
            for i in range(n):
                v = src[i * w + j]
                if want_max:
                    while dq and src[dq[-1] * w + j] <= v:
                        dq.pop()
                else:
                    while dq and src[dq[-1] * w + j] >= v:
                        dq.pop()
                dq.append(i)
                if dq[0] <= i - a:
                    dq.popleft()
                if i >= a - 1:
                    dst[(i - a + 1) * w + j] = src[dq[0] * w + j]

    ans = 0
    for i in range(h * w):
        ans = (ans + cmax[i] * cmin[i]) % MOD
    print(ans)


if __name__ == "__main__":
    main()
