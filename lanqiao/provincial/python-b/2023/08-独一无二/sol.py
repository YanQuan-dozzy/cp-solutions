# 蓝桥杯 2023 省赛 Python B 组 · H · 独一无二
# 对每个 i，求删多少条边能让 1 到 i 的最短路唯一（长度不变）。
# 做法：Dijkstra 求最短路；统计每个点 v 的「最短路入边」条数 c_v
# （u,v 满足 dist[u]+w == dist[v]），答案 = max(0, c_v - 1)；不可达输出 -1。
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

    indeg = [0] * (n + 1)
    for u in range(1, n + 1):
        if dist[u] == INF:
            continue
        for v, w in adj[u]:
            if dist[u] + w == dist[v]:
                indeg[v] += 1

    out = []
    for v in range(1, n + 1):
        if dist[v] == INF:
            out.append(-1)
        else:
            out.append(max(0, indeg[v] - 1))
    sys.stdout.write("\n".join(map(str, out)) + "\n")


if __name__ == "__main__":
    main()
