import sys
from collections import deque

INF = 1 << 30


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    T = int(data[p]); p += 1
    out = []

    for _ in range(T):
        n = int(data[p]); p += 1
        adj = [[] for _ in range(n + 1)]
        for _ in range(n):
            r = int(data[p])
            b = int(data[p + 1])
            p += 2
            adj[r].append(b)

        matchL = [0] * (n + 1)
        matchR = [0] * (n + 1)
        dist = [0] * (n + 1)
        it = [0] * (n + 1)
        chosen = [0] * (n + 1)
        distNil = INF

        def bfs():
            nonlocal distNil
            dq = deque()
            for u in range(1, n + 1):
                if matchL[u] == 0:
                    dist[u] = 0
                    dq.append(u)
                else:
                    dist[u] = INF
            distNil = INF
            while dq:
                u = dq.popleft()
                du = dist[u]
                if du >= distNil:
                    continue
                for v in adj[u]:
                    u2 = matchR[v]
                    if u2 == 0:
                        if du + 1 < distNil:
                            distNil = du + 1
                    elif dist[u2] == INF:
                        dist[u2] = du + 1
                        dq.append(u2)
            return distNil != INF

        def dfs(start):
            path = [start]
            while path:
                u = path[-1]
                pushed = False
                au = adj[u]
                while it[u] < len(au):
                    v = au[it[u]]
                    it[u] += 1
                    u2 = matchR[v]
                    if u2 == 0:
                        if dist[u] + 1 != distNil:
                            continue
                        chosen[u] = v
                        for x in path:
                            matchL[x] = chosen[x]
                            matchR[chosen[x]] = x
                        return True
                    if dist[u2] == dist[u] + 1:
                        chosen[u] = v
                        path.append(u2)
                        pushed = True
                        break
                if not pushed:
                    dist[u] = INF
                    path.pop()
            return False

        matching = 0
        while bfs():
            for i in range(n + 1):
                it[i] = 0
            for u in range(1, n + 1):
                if matchL[u] == 0 and dfs(u):
                    matching += 1

        out.append(str(n + matching))

    sys.stdout.write("\n".join(out) + "\n")


main()
