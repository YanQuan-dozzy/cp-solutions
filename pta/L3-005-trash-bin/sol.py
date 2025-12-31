import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 4:
        return
    pos = 0
    N = int(data[pos]); M = int(data[pos + 1]); K = int(data[pos + 2]); DS = int(data[pos + 3])
    pos += 4

    V = N + M
    adj = [[] for _ in range(V + 1)]

    def parse(tok):
        s = tok.decode()
        if s[0] == 'G':
            return N + int(s[1:])
        return int(s)

    for _ in range(K):
        u = parse(data[pos])
        v = parse(data[pos + 1])
        d = int(data[pos + 2])
        pos += 3
        adj[u].append((v, d))
        adj[v].append((u, d))

    INF = 4 * 10 ** 18
    best_idx = -1
    best_min = -1
    best_sum = 0

    for g in range(1, M + 1):
        src = N + g
        dist = [INF] * (V + 1)
        dist[src] = 0
        pq = [(0, src)]
        while pq:
            d, u = heapq.heappop(pq)
            if d != dist[u]:
                continue
            for v, w in adj[u]:
                nd = d + w
                if nd < dist[v]:
                    dist[v] = nd
                    heapq.heappush(pq, (nd, v))

        mn = INF
        s = 0
        ok = True
        for i in range(1, N + 1):
            di = dist[i]
            if di == INF or di > DS:
                ok = False
                break
            if di < mn:
                mn = di
            s += di
        if not ok:
            continue
        if mn > best_min or (mn == best_min and s < best_sum):
            best_min = mn
            best_sum = s
            best_idx = g

    if best_idx == -1:
        sys.stdout.write("No Solution\n")
    else:
        kmin = best_min * 10
        kavg = (20 * best_sum + N) // (2 * N)
        sys.stdout.write("G%d\n%d.%d %d.%d\n" % (best_idx, kmin // 10, kmin % 10, kavg // 10, kavg % 10))


main()
