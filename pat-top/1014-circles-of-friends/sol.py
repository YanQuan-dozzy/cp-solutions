import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    adj = [[] for _ in range(n + 1)]
    parent = list(range(n + 1))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    idx = 1
    for i in range(1, n + 1):
        k = int(data[idx]); idx += 1
        for _ in range(k):
            q = int(data[idx]); idx += 1
            adj[i].append(q)
            adj[q].append(i)
            ri, rq = find(i), find(q)
            if ri != rq:
                parent[ri] = rq

    circles = len({find(i) for i in range(1, n + 1)})

    diam = [0] * (n + 1)
    answer = 0
    for s in range(1, n + 1):
        dist = [-1] * (n + 1)
        dist[s] = 0
        q = deque([s])
        ecc = 0
        while q:
            u = q.popleft()
            if dist[u] > ecc:
                ecc = dist[u]
            for v in adj[u]:
                if dist[v] < 0:
                    dist[v] = dist[u] + 1
                    q.append(v)
        d = max(ecc - 1, 0)
        r = find(s)
        if d > diam[r]:
            diam[r] = d

    answer = max(diam[1:n + 1])
    sys.stdout.write(f"{circles} {answer}\n")


main()
