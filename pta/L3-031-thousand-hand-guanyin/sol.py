import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])

    tab = {}
    keyof = []
    edges = set()
    prev = None

    for i in range(1, n + 1):
        tok = data[i]
        cur = []
        for s in tok.split(b'.'):
            s = s[:3]
            idx = tab.get(s)
            if idx is None:
                idx = len(keyof)
                tab[s] = idx
                keyof.append(s)
            cur.append(idx)
        if prev is not None and len(cur) == len(prev):
            for a, b in zip(prev, cur):
                if a != b:
                    edges.add((a, b))
                    break
        prev = cur

    m = len(keyof)
    order = sorted(range(m), key=keyof.__getitem__)
    rank = [0] * m
    for r, o in enumerate(order):
        rank[o] = r

    es = sorted({(rank[u], rank[v]) for u, v in edges})
    start = [0] * (m + 1)
    for u, _ in es:
        start[u + 1] += 1
    for i in range(m):
        start[i + 1] += start[i]
    adj = [0] * len(es)
    pos = start[:m]
    indeg = [0] * m
    for u, v in es:
        adj[pos[u]] = v
        pos[u] += 1
        indeg[v] += 1

    heap = [i for i in range(m) if indeg[i] == 0]
    heapq.heapify(heap)
    ans = []
    while heap:
        u = heapq.heappop(heap)
        ans.append(u)
        for k in range(start[u], start[u + 1]):
            v = adj[k]
            indeg[v] -= 1
            if indeg[v] == 0:
                heapq.heappush(heap, v)

    out = b'.'.join(keyof[order[x]] for x in ans)
    sys.stdout.buffer.write(out + b'\n')


main()
