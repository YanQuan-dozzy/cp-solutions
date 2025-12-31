# 蓝桥杯 2025 国赛 Python B 组 · H · 机器人充电站规划
# 型号 i 的负载权重 w_i = c_i/t_i；把所有机器人（含 r_i 个副本）分到 k 个充电站，
# 每站负载为站内权重之和，最小化最大负载率。这是受限分组（装箱）问题。
# 二分最终百分比 q：存在分配使每站负载严格小于 (2q+1)/200，等价于四舍五入后
# 最大负载率 ≤ q（半值上进，边界用严格小于）。可行性先用 LPT 贪心快速判定，
# 贪心放不下再带回溯的 DFS（权重降序、相同负载站去重、空站对称剪枝、剩余重量下界剪枝）。
# 规模 n, k ≤ 10，r_i ≤ 10。
import sys
from fractions import Fraction


def feasible(items, k, cap: Fraction) -> bool:
    R = len(items)
    # 贪心（每次放入当前最轻的站）能放下则直接接受，避免无谓搜索
    greedy = [Fraction(0)] * k
    for w in items:
        j = min(range(k), key=lambda x: greedy[x])
        greedy[j] += w
    if max(greedy) < cap:
        return True

    bins = [Fraction(0)] * k
    suffix = [Fraction(0)] * (R + 1)
    for i in range(R - 1, -1, -1):
        suffix[i] = suffix[i + 1] + items[i]
    capk = k * cap
    used = Fraction(0)

    def dfs(idx: int) -> bool:
        nonlocal used
        if idx == R:
            return True
        # 重量下界：剩余物品总重必须能放进剩余空闲容量
        if suffix[idx] > capk - used:
            return False
        w = items[idx]
        seen = set()
        for j in range(k):
            if bins[j] in seen:
                continue
            seen.add(bins[j])
            if bins[j] + w >= cap:  # 边界严格小于
                continue
            bins[j] += w
            used += w
            if dfs(idx + 1):
                return True
            used -= w
            bins[j] -= w
            if bins[j] == 0:  # 空站对称：其余空站不必再试
                break
        return False

    return dfs(0)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    k = int(data[1])
    weights = []
    p = 2
    for _ in range(n):
        t = int(data[p])
        c = int(data[p + 1])
        p += 2
        weights.append(Fraction(c, t))
    counts = list(map(int, data[p:p + n]))

    expanded = []
    for w, r in zip(weights, counts):
        expanded.extend([w] * r)
    expanded.sort(reverse=True)

    lo, hi = 0, 100
    while lo < hi:
        mid = (lo + hi) // 2
        cap = Fraction(2 * mid + 1, 200)
        if feasible(expanded, k, cap):
            hi = mid
        else:
            lo = mid + 1
    print(lo)


if __name__ == "__main__":
    main()
