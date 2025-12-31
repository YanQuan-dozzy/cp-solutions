import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 4:
        return
    pos = 0
    N = int(data[pos]); K = int(data[pos + 1])
    start = data[pos + 2].decode()
    target = data[pos + 3].decode()
    pos += 4

    ids = {}
    names = []
    enemy = []

    def get_id(s):
        if s in ids:
            return ids[s]
        i = len(names)
        ids[s] = i
        names.append(s)
        enemy.append(0)
        return i

    s = get_id(start)
    for _ in range(N - 1):
        city = data[pos].decode()
        e = int(data[pos + 1])
        pos += 2
        u = get_id(city)
        enemy[u] = e

    t = get_id(target)
    n = len(names)
    graph = [[] for _ in range(n)]
    for _ in range(K):
        a = data[pos].decode()
        b = data[pos + 1].decode()
        d = int(data[pos + 2])
        pos += 3
        u = get_id(a)
        v = get_id(b)
        graph[u].append((v, d))
        graph[v].append((u, d))

    INF = 4 * 10 ** 18
    dist = [INF] * n
    ways = [0] * n
    towns = [0] * n
    kill = [0] * n
    pre = [-1] * n

    dist[s] = 0
    ways[s] = 1
    pq = [(0, s)]
    while pq:
        d, u = heapq.heappop(pq)
        if d != dist[u]:
            continue
        for v, w in graph[u]:
            nd = d + w
            if nd < dist[v]:
                dist[v] = nd
                ways[v] = ways[u]
                towns[v] = towns[u] + 1
                kill[v] = kill[u] + enemy[v]
                pre[v] = u
                heapq.heappush(pq, (nd, v))
            elif nd == dist[v]:
                ways[v] += ways[u]
                nt = towns[u] + 1
                nk = kill[u] + enemy[v]
                if nt > towns[v] or (nt == towns[v] and nk > kill[v]):
                    towns[v] = nt
                    kill[v] = nk
                    pre[v] = u

    path = []
    cur = t
    while cur != -1:
        path.append(cur)
        cur = pre[cur]
    path.reverse()

    sys.stdout.write("->".join(names[i] for i in path) + "\n")
    sys.stdout.write("%d %d %d\n" % (ways[t], dist[t], kill[t]))


main()
