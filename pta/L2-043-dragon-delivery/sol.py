import sys


def main():
    sys.setrecursionlimit(1_000_000)
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    m = int(data[p]); p += 1

    par = [0] * (n + 1)
    root = 1
    for i in range(1, n + 1):
        par[i] = int(data[p]); p += 1
        if par[i] == -1:
            root = i

    depth = [-1] * (n + 1)
    depth[root] = 0
    for i in range(1, n + 1):
        if depth[i] >= 0:
            continue
        path = []
        u = i
        while u != -1 and depth[u] < 0:
            path.append(u)
            u = par[u]
        d = -1 if u == -1 else depth[u]
        for v in reversed(path):
            d += 1
            depth[v] = d

    covered = [False] * (n + 1)
    covered[root] = True
    edges = 0
    mx = 0
    out = []
    for _ in range(m):
        x = int(data[p]); p += 1
        if depth[x] > mx:
            mx = depth[x]
        while x != -1 and not covered[x]:
            covered[x] = True
            edges += 1
            x = par[x]
        out.append(str(2 * edges - mx))

    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
