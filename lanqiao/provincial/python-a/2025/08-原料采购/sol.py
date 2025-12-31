# 蓝桥杯 2025 省赛 Python A 组 · H · 原料采购
# 算法：行驶费只取决于最远点，枚举最远点，用按价格的大根堆只保留最便宜的 m 个单位；复杂度 O(n log n)
import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    m = int(data[idx]); idx += 1
    o = int(data[idx]); idx += 1

    pq = []          # (-价格, 数量)：堆顶是已选里最贵的
    vol = 0
    cost = 0
    ans = None
    for _ in range(n):
        a = int(data[idx]); b = int(data[idx + 1]); c = int(data[idx + 2])
        idx += 3
        heapq.heappush(pq, (-a, b))
        vol += b
        cost += a * b
        while vol > m:                       # 丢掉最贵的部分，只留最便宜的 m 个单位
            np_, q = heapq.heappop(pq)
            take = min(vol - m, q)
            vol -= take
            cost -= take * (-np_)
            if q > take:
                heapq.heappush(pq, (np_, q - take))
        if vol == m:
            cand = cost + o * c              # 行驶费按最远点 c 计
            if ans is None or cand < ans:
                ans = cand

    print(-1 if ans is None else ans)


if __name__ == "__main__":
    main()
