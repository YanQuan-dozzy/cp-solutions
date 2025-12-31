import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    pos = 0
    n = int(data[pos]); m = int(data[pos + 1]); pos += 2

    adj = [[] for _ in range(n)]
    for _ in range(m):
        u = int(data[pos]); v = int(data[pos + 1]); ow = int(data[pos + 2])
        ln = int(data[pos + 3]); tm = int(data[pos + 4])
        pos += 5
        adj[u].append((v, ln, tm))
        if not ow:
            adj[v].append((u, ln, tm))

    st = int(data[pos]); ed = int(data[pos + 1])

    INF = 4 * 10 ** 18

    def dijkstra(by_time):
        d1 = [INF] * n
        d2 = [INF] * n
        prev = [-1] * n
        d1[st] = 0
        d2[st] = 0
        pq = [(0, 0, st)]
        while pq:
            c1, c2, u = heapq.heappop(pq)
            if c1 != d1[u] or c2 != d2[u]:
                continue
            for v, ln, tm in adj[u]:
                w1 = tm if by_time else ln
                w2 = ln if by_time else 1
                n1 = c1 + w1
                n2 = c2 + w2
                if n1 < d1[v] or (n1 == d1[v] and n2 < d2[v]):
                    d1[v] = n1
                    d2[v] = n2
                    prev[v] = u
                    heapq.heappush(pq, (n1, n2, v))
        return d1[ed], prev

    T, pf = dijkstra(True)
    D, ps = dijkstra(False)

    def build(prev):
        path = []
        v = ed
        while v != -1:
            path.append(v)
            v = prev[v]
        path.reverse()
        return path

    path_f = build(pf)
    path_s = build(ps)

    def fmt(p):
        return " => ".join(map(str, p))

    out = []
    if path_f == path_s:
        out.append("Time = %d; Distance = %d: %s" % (T, D, fmt(path_f)))
    else:
        out.append("Time = %d: %s" % (T, fmt(path_f)))
        out.append("Distance = %d: %s" % (D, fmt(path_s)))
    sys.stdout.write("\n".join(out) + "\n")


main()
