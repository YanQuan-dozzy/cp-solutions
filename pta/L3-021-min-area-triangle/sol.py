import sys
import math


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    nums = list(map(int, data[1:1 + 2 * n]))
    xs = nums[0::2]
    ys = nums[1::2]

    if len(set(zip(xs, ys))) < n:
        sys.stdout.write("0.000\n")
        return

    atan2 = math.atan2
    pi = math.pi
    tau = 2.0 * pi
    pts = list(zip(xs, ys))
    BIG = 1 << 62
    ans = BIG

    for i in range(n):
        xi = xs[i]
        yi = ys[i]
        # 极角 [0, 2pi) 上的 (角度, dx, dy)，零向量（极点自身）排除
        vecs = [((a if a >= 0.0 else a + tau), dx, dy)
                for x, y in pts
                if ((dx := x - xi) is not None) and ((dy := y - yi) is not None)
                and (dx or dy) and ((a := atan2(dy, dx)) is not None)]
        vecs.sort()

        # 全局相邻对 = 上半平面内部 + 下半平面内部 + 跨 2*pi 接缝那一对；
        # 首尾相接的 (最后, 最前) 一对 C++ 版不检查，这里同样跳过。
        prev = vecs[0]
        ay = prev[2]
        ax = prev[1]
        best = BIG
        for cur in vecs[1:]:
            bx = cur[1]
            by = cur[2]
            c = ax * by - ay * bx
            if c < 0:
                c = -c
            if c < best:
                best = c
            ax = bx
            ay = by
        if best < ans:
            ans = best
            if ans == 0:
                break

    sys.stdout.write("%.3f\n" % (ans / 2.0))


main()
