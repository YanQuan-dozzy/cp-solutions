import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    src = data[idx].decode(); idx += 1
    dst = data[idx].decode(); idx += 1
    n = int(data[idx]); idx += 1

    es = []
    for _ in range(n):
        a = data[idx].decode(); idx += 1
        b = data[idx].decode(); idx += 1
        c = int(data[idx]); idx += 1
        es.append((a, b, c))

    id_ = {}

    def get_id(s):
        if s not in id_:
            id_[s] = len(id_)
        return id_[s]

    get_id(src)
    get_id(dst)
    for a, b, _ in es:
        get_id(a)
        get_id(b)

    V = len(id_)
    graph = [[] for _ in range(V)]      # [to, cap, rev_index]

    def add_edge(u, v, c):
        graph[u].append([v, c, len(graph[v])])
        graph[v].append([u, 0, len(graph[u]) - 1])

    for a, b, c in es:
        add_edge(id_[a], id_[b], c)

    s, t = id_[src], id_[dst]

    def bfs():
        level = [-1] * V
        level[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for e in graph[u]:
                if e[1] > 0 and level[e[0]] < 0:
                    level[e[0]] = level[u] + 1
                    q.append(e[0])
        return level if level[t] >= 0 else None

    def dfs(u, t, f, level, it):
        if u == t:
            return f
        while it[u] < len(graph[u]):
            e = graph[u][it[u]]
            v, cap, rev = e
            if cap > 0 and level[v] == level[u] + 1:
                d = dfs(v, t, min(f, cap), level, it)
                if d > 0:
                    e[1] -= d
                    graph[v][rev][1] += d
                    return d
            it[u] += 1
        return 0

    sys.setrecursionlimit(10000)
    flow = 0
    while True:
        level = bfs()
        if level is None:
            break
        it = [0] * V
        while True:
            f = dfs(s, t, 10 ** 18, level, it)
            if f == 0:
                break
            flow += f

    sys.stdout.write(str(flow) + "\n")


main()
