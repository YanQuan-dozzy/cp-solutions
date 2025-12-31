# 蓝桥杯 2026 省赛 Python A 组 · H · 购电优化
# 算法：与 lanqiao/provincial/grad/2026/22-购电优化 同一贪心——把「每段可买的电」看成一个按价格排序的货架：
#       第 i 段进货 c_i 价最多 w_i+k 单位，先取走最便宜的 w_i 单位付账，再把货架总量压到 k（丢最贵的）。
#       用「价格->剩余量」字典 + 最小堆/最大堆（惰性删除）维护；复杂度 O(n log n)
import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, k = int(data[0]), int(data[1])
    w = [int(x) for x in data[2:2 + n]]
    c = [int(x) for x in data[2 + n:2 + 2 * n]]

    amt = {}            # 价格 -> 货架上剩余电量
    lo = []             # 最小堆（取最便宜）
    hi = []             # 最大堆，存负价格（丢最贵）
    vol = 0
    cost = 0

    for i in range(n):
        price = c[i]
        qty = w[i] + k                 # 本段最多能买：当场用 w_i + 最多存 k
        amt[price] = amt.get(price, 0) + qty
        heapq.heappush(lo, price)
        heapq.heappush(hi, -price)
        vol += qty

        need = w[i]                    # 先满足本段消耗，优先用最便宜的电
        while need > 0:
            while amt.get(lo[0], 0) == 0:
                heapq.heappop(lo)
            p = lo[0]
            take = need if need < amt[p] else amt[p]
            cost += take * p
            amt[p] -= take
            need -= take
            vol -= take
            if amt[p] == 0:
                heapq.heappop(lo)

        while vol > k:                 # 电池装不下的部分：扔掉最贵的（以后也用不上）
            while amt.get(-hi[0], 0) == 0:
                heapq.heappop(hi)
            p = -hi[0]
            drop = vol - k
            if drop > amt[p]:
                drop = amt[p]
            amt[p] -= drop
            vol -= drop
            if amt[p] == 0:
                heapq.heappop(hi)

    print(cost)


if __name__ == "__main__":
    main()
