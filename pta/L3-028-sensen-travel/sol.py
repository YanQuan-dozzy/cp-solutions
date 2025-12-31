import sys
import heapq

INF = 1 << 62


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); m = int(data[p + 1]); q = int(data[p + 2]); p += 3

    g = [[] for _ in range(n + 1)]
    rg = [[] for _ in range(n + 1)]
    for _ in range(m):
        u = int(data[p]); v = int(data[p + 1])
        c = int(data[p + 2]); d = int(data[p + 3])
        p += 4
        g[u].append((v, c))
        rg[v].append((u, d))

    a = [0] * (n + 1)
    for i in range(1, n + 1):
        a[i] = int(data[p]); p += 1

    def dijkstra(src, graph):
        dist = [INF] * (n + 1)
        dist[src] = 0
        pq = [(0, src)]
        while pq:
            du, u = heapq.heappop(pq)
            if du != dist[u]:
                continue
            for v, w in graph[u]:
                nd = du + w
                if nd < dist[v]:
                    dist[v] = nd
                    heapq.heappush(pq, (nd, v))
        return dist

    C = dijkstra(1, g)
    D = dijkstra(n, rg)

    val = [INF] * (n + 1)
    hp = []
    for i in range(1, n + 1):
        if C[i] < INF and D[i] < INF:
            val[i] = C[i] + (D[i] + a[i] - 1) // a[i]
            hp.append((val[i], i))
    heapq.heapify(hp)

    out = []
    for _ in range(q):
        x = int(data[p]); na = int(data[p + 1]); p += 2
        a[x] = na
        if C[x] < INF and D[x] < INF:
            val[x] = C[x] + (D[x] + a[x] - 1) // a[x]
            heapq.heappush(hp, (val[x], x))
        else:
            val[x] = INF
        while hp[0][0] != val[hp[0][1]]:
            heapq.heappop(hp)
        out.append(str(hp[0][0]))

    sys.stdout.write("\n".join(out) + "\n")


main()
