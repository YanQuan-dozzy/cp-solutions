# 蓝桥杯 2026 国赛 Python B 组 · F · 仓库管理
# 二分答案：设单个货架最多放 cap 个。固定 cap 时，总耗电量可取到的区间为
#   [min_cost, max_cost]：min_cost 优先往便宜的 1..M 号货架放，max_cost 优先往贵的 M..1 号放。
# 各货架容量相同、单价连续，可选总费用在该区间内连续（贪心交换可知区间内每个整数都能取到）。
# 方案存在当且仅当 [min_cost, max_cost] 与 [L, R] 有交集。可行性随 cap 单调，二分最小 cap。
# 单次费用计算 O(M)，二分 O(log N)，总时间 O(M log N)，空间 O(1)。
import sys


def min_cost(n: int, m: int, cap: int) -> int:
    rem, cost = n, 0
    for i in range(1, m + 1):
        t = min(cap, rem)
        cost += t * i
        rem -= t
        if rem == 0:
            break
    return cost


def max_cost(n: int, m: int, cap: int) -> int:
    rem, cost = n, 0
    for i in range(m, 0, -1):
        t = min(cap, rem)
        cost += t * i
        rem -= t
        if rem == 0:
            break
    return cost


def feasible(n: int, m: int, L: int, R: int, cap: int) -> bool:
    return max(min_cost(n, m, cap), L) <= min(max_cost(n, m, cap), R)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    N, M, L, R = map(int, data[:4])

    if not feasible(N, M, L, R, N):
        print(-1)
        return

    lo, hi = (N + M - 1) // M, N
    while lo < hi:
        mid = (lo + hi) // 2
        if feasible(N, M, L, R, mid):
            hi = mid
        else:
            lo = mid + 1
    print(lo)


if __name__ == "__main__":
    main()
