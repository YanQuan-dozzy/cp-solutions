# 蓝桥杯 2023 省赛 Python B 组 · J · 混乱的数组
# 构造最短、字典序最小的正整数数组，使其恰有 x 个逆序对。
# 最短长度 n 满足 n(n-1)/2 >= x；在 1..n 的排列里按位贪心：
# 放第 r 小的未用数（r 从 0 数）会贡献 r 个逆序对，剩余最多 C(m-1,2) 个，
# 因此 r 取 max(0, x - C(m-1,2)) 即得字典序最小。用树状数组选第 k 个未用数。
import sys


def main():
    x = int(sys.stdin.buffer.read().split()[0])
    lo, hi = 1, 1
    while hi * (hi - 1) // 2 < x:
        hi *= 2
    while lo < hi:
        mid = (lo + hi) // 2
        if mid * (mid - 1) // 2 >= x:
            hi = mid
        else:
            lo = mid + 1
    n = lo

    # 树状数组：1 表示该值还没用过
    bit = [0] * (n + 2)

    def add(i, v):
        while i <= n:
            bit[i] += v
            i += i & -i

    def kth(k):                       # 第 k 个未用数（k 从 1 起）
        idx = 0
        step = 1 << (n.bit_length())
        while step:
            nxt = idx + step
            if nxt <= n and bit[nxt] < k:
                idx = nxt
                k -= bit[nxt]
            step >>= 1
        return idx + 1

    def count_less(v):                # 当前未用数中 < v 的个数
        r = 0
        i = v - 1
        while i > 0:
            r += bit[i]
            i -= i & -i
        return r

    for v in range(1, n + 1):
        add(v, 1)

    ans = []
    rem = x
    m = n
    for _ in range(n):
        cmax = (m - 1) * (m - 2) // 2 if m >= 2 else 0
        r = max(0, rem - cmax)                 # 需要的最小「比它小的未用数个数」
        v = kth(r + 1)
        ans.append(v)
        add(v, -1)
        rem -= count_less(v)
        m -= 1
    print(n)
    print(" ".join(map(str, ans)))


if __name__ == "__main__":
    main()
