# 蓝桥杯 2023 国赛 Python A 组 · G · 等腰三角形
# 题意：每次操作把任意一个数 ±1，使序列中任取三个数都能组成等腰三角形，求最少操作次数。
# 结论：目标序列至多两种取值 x < y；仅当 x 出现 >=2 次时还需三角形不等式 2x > y。
# 做法：排序 + 前缀和，枚举分界点 p（前 p 个改成 x、后 n-p 个改成 y）。
#   固定 p 时两组代价都是凸的分段线性函数，最优解只落在三类点：
#     1) x = 前缀中位数，y = 后缀中位数并夹到 [x+1, 2x-1]；
#     2) y = 后缀中位数，x = max(前缀中位数, ceil((y+1)/2))；
#     3) 约束取等 y = 2x-1，F(x)=Cp(x)+Cs(2x-1) 凸，找相邻差 S(x)=F(x+1)-F(x) 首次非负处。
#   再与「全部改成同一个数（中位数）」取最小。
# 加速：S(x) 关于 x 单调不减，且极小点只落在断点（所有 a_i 与 ceil((a_i+1)/2)）上。
#   预存断点上的计数后，S 的判定是 O(1) 比较；又因为极小点随 p 移动很慢，逐 p 从上一位置
#   小步走到位（步数超限则退回整段二分），摊还后每层只有几次判定。
import sys
from bisect import bisect_left, bisect_right


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = sorted(map(int, data[1:1 + n]))
    if n < 3:
        print(0)
        return

    pre = [0] * (n + 1)
    s = 0
    for i in range(n):
        s += a[i]
        pre[i + 1] = s
    total = s
    br = bisect_right
    last = n - 1

    # 方案一：全部改成中位数
    m = a[n >> 1]
    k = br(a, m)
    best = m * k - pre[k] + (total - pre[k]) - m * (n - k)

    # ---- 断点表：候选 3 的极小点只可能是 a_i 或 ceil((a_i+1)/2) ----
    bp = sorted(a + [(v + 1) >> 1 for v in a] + [(v + 2) >> 1 for v in a])
    M = len(bp)
    C1 = [0] * M        # #{a_i <= bp[j]}
    C2 = [0] * M        # #{a_i <= 2*bp[j]-1}
    C3 = [0] * M        # #{a_i <= 2*bp[j]}
    i1 = i2 = i3 = 0
    for j in range(M):
        v = bp[j]
        while i1 < n and a[i1] <= v:
            i1 += 1
        t2 = 2 * v - 1
        while i2 < n and a[i2] <= t2:
            i2 += 1
        t3 = 2 * v
        while i3 < n and a[i3] <= t3:
            i3 += 1
        C1[j] = i1
        C2[j] = i2
        C3[j] = i3

    def slope(j: int, p: int, np_: int) -> int:
        """候选 3 的相邻差 S(bp[j]) = F(x+1)-F(x)，x=bp[j]。"""
        L1 = C1[j]
        if L1 > p:
            L1 = p
        L2 = C2[j] - p
        if L2 < 0:
            L2 = 0
        elif L2 > np_:
            L2 = np_
        st = C2[j]
        if st < p:
            st = p
        ee = C3[j] - st
        if ee < 0:
            ee = 0
        elif ee > np_ - L2:
            ee = np_ - L2
        return 2 * L1 - p + 2 * (2 * L2 + ee - np_)

    for p in range(1, n):
        xm = a[(p - 1) >> 1]                 # 前缀中位数
        ym = a[p + ((n - p - 1) >> 1)]       # 后缀中位数
        np_ = n - p

        i0 = br(a, xm)
        if i0 > p:
            i0 = p
        c1 = xm * i0 - pre[i0] + (pre[p] - pre[i0]) - xm * (p - i0)

        # 候选 1：x = xm，y 夹到 [xm+1, 2xm-1]
        lo_y = xm + 1
        y = ym if ym > lo_y else lo_y
        if p >= 2 and y > 2 * xm - 1:
            y = 2 * xm - 1
        if y >= lo_y:
            j = br(a, y)
            if j < p:
                j = p
            v = c1 + y * (j - p) - (pre[j] - pre[p]) + (total - pre[j]) - y * (n - j)
            if v < best:
                best = v

        if p < 2:
            continue

        # 候选 2：y = ym，x 抬到刚好满足 2x > y
        xx = (ym + 2) >> 1
        if xx < xm:
            xx = xm
        if xx < ym:
            i0 = br(a, xx)
            if i0 > p:
                i0 = p
            j = br(a, ym)
            if j < p:
                j = p
            v = (xx * i0 - pre[i0] + (pre[p] - pre[i0]) - xx * (p - i0)
                 + ym * (j - p) - (pre[j] - pre[p]) + (total - pre[j]) - ym * (n - j))
            if v < best:
                best = v

        # 候选 3 的下界：前缀代价不低于 c1，后缀代价不低于「全改成后缀中位数」
        jm = br(a, ym)
        if jm < p:
            jm = p
        if c1 + ym * (jm - p) - (pre[jm] - pre[p]) + (total - pre[jm]) - ym * (n - jm) >= best:
            continue

        # 候选 3：y = 2x-1，取 S(x) 首次非负的断点
        base = bisect_left(bp, xm)
        lo = last if last > base else base
        if lo >= M:
            lo = M - 1
        # 先向小走到边界
        steps = 0
        while lo > base and slope(lo - 1, p, np_) >= 0:
            lo -= 1
            steps += 1
            if steps > 200:
                break
        if steps > 200:
            lo, hi = base, M - 1
            while lo < hi:
                mid = (lo + hi) >> 1
                if slope(mid, p, np_) >= 0:
                    hi = mid
                else:
                    lo = mid + 1
        else:
            # 再向大走到边界
            while lo < M - 1 and slope(lo, p, np_) < 0:
                lo += 1
                steps += 1
                if steps > 200:
                    break
            if steps > 200:
                lo, hi = base, M - 1
                while lo < hi:
                    mid = (lo + hi) >> 1
                    if slope(mid, p, np_) >= 0:
                        hi = mid
                    else:
                        lo = mid + 1
        last = lo
        x = bp[lo]
        y = 2 * x - 1
        i0 = br(a, x)
        if i0 > p:
            i0 = p
        j = br(a, y)
        if j < p:
            j = p
        v = (x * i0 - pre[i0] + (pre[p] - pre[i0]) - x * (p - i0)
             + y * (j - p) - (pre[j] - pre[p]) + (total - pre[j]) - y * (n - j))
        if v < best:
            best = v

    print(best)


if __name__ == "__main__":
    main()
