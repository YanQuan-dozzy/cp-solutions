# 蓝桥杯 2023 国赛 Python A 组 · G · 等腰三角形
# 结论：任意三个都能组成等腰三角形  <=>  最终序列至多两种取值 x<y，且仅当 x 出现 >=2 次时需 y<2x。
# 做法：排序 + 前缀和。枚举分界点 k（前 k 个改成 x，后 n-k 个改成 y）：
#   * 两侧的代价函数 Cp(x)、Cs(y) 都是凸的分段线性函数；
#   * 无约束最优点就是各自中位数，若已满足 2x>y 直接取；否则沿"x 抬到刚好够"的边界，
#     对 φ(x)=Cp(x)+Cs(min(y,2x-1)) 求极小：φ 是凸函数，用导数二分定位极小点。
# 复杂度：O(n log n log V)。
import sys
from bisect import bisect_left


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = sorted(int(x) for x in data[1:1 + n])
    if n < 3:
        print(0)
        return

    pre = [0] * (n + 1)
    for i in range(n):
        pre[i + 1] = pre[i] + a[i]

    def cost_group(l: int, r: int, t: int) -> int:
        """把 a[l:r] 全部改成 t 的代价。O(log n)。"""
        if l >= r:
            return 0
        idx = bisect_left(a, t, l, r)
        return t * (idx - l) - (pre[idx] - pre[l]) + (pre[r] - pre[idx]) - t * (r - idx)

    best = cost_group(0, n, a[n // 2])            # 全部改成同一个值

    # k=1：较小值只出现 1 次，不受三角不等式约束；后缀 y 取中位数，小数 x 取 min(a[0], y-1)
    if n >= 3:
        def f1(y: int) -> int:
            x = a[0] if y > a[0] else y - 1
            return cost_group(1, n, y) + (a[0] - x)

        lo, hi = a[1], a[n - 1]          # f1 关于 y 是凸函数，三分求极小
        while hi - lo > 3:
            m1 = lo + (hi - lo) // 3
            m2 = hi - (hi - lo) // 3
            if f1(m1) <= f1(m2):
                hi = m2
            else:
                lo = m1
        best = min(best, min(f1(y) for y in range(lo, hi + 1)))

    for k in range(2, n):
        xm = a[(k - 1) // 2]
        ym = a[k + (n - k - 1) // 2]
        if 2 * xm - 1 >= ym:
            c = cost_group(0, k, xm) + cost_group(k, n, ym)
        else:
            x0 = (ym + 2) // 2            # 使 2x-1 >= ym 的最小整数 x

            def slope(x: int) -> int:
                s = 2 * bisect_left(a, x, 0, k) - k          # Cp'(x)
                y = 2 * x - 1
                if y < ym:
                    s += 2 * (2 * (bisect_left(a, y, k, n) - k) - (n - k))   # 2*Cs'(2x-1)
                return s

            lo, hi = xm, x0
            while lo < hi:                # 找第一个斜率 >= 0 的点
                mid = (lo + hi) // 2
                if slope(mid) >= 0:
                    hi = mid
                else:
                    lo = mid + 1
            c = 10 ** 30
            for x in (lo, max(xm, lo - 1), min(x0, lo + 1)):
                y = 2 * x - 1
                if y > ym:
                    y = ym
                v = cost_group(0, k, x) + cost_group(k, n, y)
                if v < c:
                    c = v
        if c < best:
            best = c
    print(best)


if __name__ == "__main__":
    main()
