import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    children = [[] for _ in range(n + 1)]
    depth = [0] * (n + 1)
    roots = []
    for i in range(1, n + 1):
        parent = int(data[i])
        if parent == -1:
            roots.append(i)
        else:
            children[parent].append(i)

    q = deque()
    for r in roots:
        depth[r] = 1
        q.append(r)
    while q:
        u = q.popleft()
        du = depth[u] + 1
        for v in children[u]:
            depth[v] = du
            q.append(v)

    max_depth = 0
    for i in range(1, n + 1):
        if depth[i] > max_depth:
            max_depth = depth[i]

    out = [str(max_depth)]
    out.append(" ".join(str(i) for i in range(1, n + 1) if depth[i] == max_depth))
    sys.stdout.write("\n".join(out) + "\n")


main()
