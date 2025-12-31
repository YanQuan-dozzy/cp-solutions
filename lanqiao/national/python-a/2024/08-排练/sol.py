# 蓝桥杯 2024 国赛 Python A 组 · H · 排练
# 条件：相邻三人间后一段间距 ≤ 2×前一段间距。给定左侧间距 L 与原间距 D，
# 把 D 拆成 k 段正间距 d1..dk：d1≤2L，d_j≤2d_{j-1}。
# 先求最少可行分段数 k（k 段翻倍最大可达 2L(2^k-1)），再二分最大可行末段
# 间距（末段是下一段的左侧间距，越大越宽松）。插入人数 = k-1。复杂度 O(n log A)。
import sys


def min_sum(v: int, k: int, L: int):
    # 末段为 v 时，反向每段取 ceil(减半) 的最小总跨度；首段超 2L 则不可行
    e = [0] * k
    e[k - 1] = v
    for j in range(k - 2, -1, -1):
        e[j] = (e[j + 1] + 1) // 2
    if e[0] > 2 * L:
        return None
    return sum(e)


def max_reach(k: int, L: int) -> int:
    # k 段每段翻倍能覆盖的最大跨度
    cap = 2 * L
    total = 0
    for _ in range(k):
        total += cap
        cap *= 2
    return total


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    if n <= 2:
        print(0)
        return

    ans = 0
    L = a[1] - a[0]
    for i in range(2, n):
        D = a[i] - a[i - 1]
        if D <= 2 * L:
            L = D
            continue

        k = 1
        while D > max_reach(k, L):
            k += 1

        lo, hi, out = 1, D, 1
        while lo <= hi:
            mid = (lo + hi) // 2
            ms = min_sum(mid, k, L)
            if ms is not None and ms <= D:
                out = mid
                lo = mid + 1
            else:
                hi = mid - 1

        ans += k - 1
        L = out

    print(ans)


if __name__ == "__main__":
    main()
