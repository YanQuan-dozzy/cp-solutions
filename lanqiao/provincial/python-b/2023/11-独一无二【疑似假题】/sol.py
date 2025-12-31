# 蓝桥杯 2023 省赛 Python B 组 · K · 独一无二【疑似假题】
# 与 H 题同题，但只问结点 n 的答案（题面残缺，故标「疑似假题」）。
# 做法同 H：Dijkstra + 统计最短路入边数，答案 = max(0, 入边数 - 1)。
import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); m = int(data[1])
    adj = [[] for _ in range(n + 1)]
    p = 2
    for _ in range(m):
        u = int(data[p]); v = int(data[p + 1]); w = int(data[p + 2]); p += 3
        adj[u].append((v, w))
        adj[v].append((u, w))

    INF = float('inf')
    dist = [INF] * (n + 1)
    dist[1] = 0
    pq = [(0, 1)]
    while pq:
        d, u = heapq.heappop(pq)
        if d > dist[u]:
            continue
        for v, w in adj[u]:
            nd = d + w
            if nd < dist[v]:
                dist[v] = nd
                heapq.heappush(pq, (nd, v))

    if dist[n] == INF:
        print(-1)
        return
    indeg = 0
    for u in range(1, n + 1):
        if dist[u] == INF:
            continue
        for v, w in adj[u]:
            if v == n and dist[u] + w == dist[n]:
                indeg += 1
    print(max(0, indeg - 1))


if __name__ == "__main__":
    main()
