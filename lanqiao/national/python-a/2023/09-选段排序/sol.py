# 蓝桥杯 2023 国赛 Python A 组 · I · 选段排序
# 算法：最优区间只有两类形态——左端点固定为 p 向右扩展（Type I），右端点固定为 q
# 向左扩展（Type II）。用树状数组维护区间元素多重集，支持求第 k 小；坐标离散化。
# 复杂度 O(n log n)，空间 O(n)。
import sys
import bisect


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    p = int(data[1])
    q = int(data[2])
    a = list(map(int, data[3:3 + n]))

    vals = sorted(set(a))
    m = len(vals)

    def idx(x: int) -> int:
        return bisect.bisect_left(vals, x) + 1

    def kth(bit, k: int) -> int:
        """树状数组上二分，返回第 k 小元素在 vals 中的 0-based 下标。"""
        pos = 0
        mask = 1
        while mask * 2 <= m:
            mask *= 2
        while mask:
            if pos + mask <= m and bit[pos + mask] < k:
                pos += mask
                k -= bit[pos]
            mask >>= 1
        return pos

    ans = -10**18

    # Type I：区间 [p, R]，左端点固定为 p
    # R < q 时 q 不受影响，A_p 取区间最小值
    mn = 10**18
    for R in range(p, q):
        mn = min(mn, a[R - 1])
    ans = max(ans, a[q - 1] - mn)

    # R >= q 时两端都在区间内：A_p 为最小值，A_q 为第 (q-p+1) 小
    bit = [0] * (m + 1)
    mn = 10**18
    k = q - p + 1
    for R in range(p, n + 1):
        i = idx(a[R - 1])
        while i <= m:
            bit[i] += 1
            i += i & -i
        mn = min(mn, a[R - 1])
        if R >= q:
            ans = max(ans, vals[kth(bit, k)] - mn)

    # Type II：区间 [L, q]，右端点固定为 q
    # L > p 时 p 不受影响，A_q 取区间最大值
    mx = -10**18
    for L in range(p + 1, q + 1):
        mx = max(mx, a[L - 1])
    ans = max(ans, mx - a[p - 1])

    # L <= p 时两端都在区间内：A_q 为最大值，A_p 为第 (p-L+1) 小
    bit = [0] * (m + 1)
    mx = -10**18
    for L in range(q, 0, -1):
        i = idx(a[L - 1])
        while i <= m:
            bit[i] += 1
            i += i & -i
        mx = max(mx, a[L - 1])
        if L <= p:
            rk = p - L + 1
            ans = max(ans, mx - vals[kth(bit, rk)])

    print(ans)


if __name__ == "__main__":
    main()
