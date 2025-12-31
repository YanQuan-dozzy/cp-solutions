# 蓝桥杯 2024 国赛 Python B 组 · J · 工厂
# 算法：把一条生产链折算成「每件最终物品所需的工人数」c。源头工序（k=0）一件成品用工 c=1/w；
# 加工边 x→y：若到 x 的用工系数为 c[x]，则过一道该工序后 c[y]=min(c[y], c[x]·k/w + 1/w)。
# 物品编号保证 x≤y，构成 DAG，按编号松弛即可。物品 i 的收益比 = a[i]/c[i]，取最大值即为所求。
# 复杂度 O(n+m)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    a = list(map(int, data[2:2 + n]))

    INF = float("inf")
    cost = [INF] * (n + 1)          # cost[i]：每件物品 i 所需工人数（最优链）
    adj = [[] for _ in range(n + 1)]

    idx = 2 + n
    for _ in range(m):
        x = int(data[idx])
        y = int(data[idx + 1])
        k = int(data[idx + 2])
        w = int(data[idx + 3])
        idx += 4
        if k == 0:
            # 第一类：不需要原材料，一个工人一天产出 w 件 y
            cost[y] = min(cost[y], 1.0 / w)
        else:
            adj[x].append((y, k, w))

    # DAG 按物品编号从小到大松弛（x ≤ y）
    for i in range(1, n + 1):
        if cost[i] == INF:
            continue
        for y, k, w in adj[i]:
            cand = cost[i] * k / w + 1.0 / w
            if cand < cost[y]:
                cost[y] = cand

    best = 0.0
    for i in range(1, n + 1):
        if a[i - 1] > 0 and cost[i] != INF:
            best = max(best, a[i - 1] / cost[i])

    print(f"{best:.2f}")


if __name__ == "__main__":
    main()
