import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    s = int(next(it))
    d = int(next(it))

    teams = [int(next(it)) for _ in range(n)]

    graph = [[] for _ in range(n)]
    for _ in range(m):
        u = int(next(it))
        v = int(next(it))
        w = int(next(it))
        graph[u].append((v, w))
        graph[v].append((u, w))

    INF = 1 << 62
    dist = [INF] * n
    ways = [0] * n
    team_sum = [0] * n
    pre = [-1] * n

    dist[s] = 0
    ways[s] = 1
    team_sum[s] = teams[s]
    pq = [(0, s)]

    while pq:
        cur_dist, u = heapq.heappop(pq)
        if cur_dist != dist[u]:
            continue
        for v, w in graph[u]:
            nd = cur_dist + w
            if nd < dist[v]:
                dist[v] = nd
                ways[v] = ways[u]
                team_sum[v] = team_sum[u] + teams[v]
                pre[v] = u
                heapq.heappush(pq, (nd, v))
            elif nd == dist[v]:
                ways[v] += ways[u]
                if team_sum[u] + teams[v] > team_sum[v]:
                    team_sum[v] = team_sum[u] + teams[v]
                    pre[v] = u

    out = ["%d %d" % (ways[d], team_sum[d])]
    path = []
    cur = d
    while cur != -1:
        path.append(cur)
        cur = pre[cur]
    path.reverse()
    out.append(" ".join(map(str, path)))
    sys.stdout.write("\n".join(out) + "\n")


main()
