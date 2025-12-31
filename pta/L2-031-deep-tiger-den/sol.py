import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    graph = [None] * (n + 1)
    indeg = [0] * (n + 1)
    for i in range(1, n + 1):
        k = int(data[pos]); pos += 1
        kids = [int(x) for x in data[pos:pos + k]]
        pos += k
        graph[i] = kids
        for v in kids:
            indeg[v] += 1

    root = 1
    for i in range(1, n + 1):
        if indeg[i] == 0:
            root = i
            break

    dist = [-1] * (n + 1)
    dist[root] = 0
    q = deque([root])
    answer = root
    while q:
        u = q.popleft()
        du = dist[u] + 1
        for v in graph[u]:
            dist[v] = du
            if du > dist[answer]:
                answer = v
            q.append(v)
    sys.stdout.write("%d\n" % answer)


main()
