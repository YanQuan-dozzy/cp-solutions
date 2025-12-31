import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    m = int(data[p]); p += 1

    adj = [[] for _ in range(n + 1)]
    for _ in range(m):
        u = int(data[p]); v = int(data[p + 1]); pr = int(data[p + 2])
        p += 3
        adj[u].append((pr, v))

    # 概率降序；并列时编号升序
    for u in range(1, n + 1):
        if len(adj[u]) > 1:
            adj[u].sort(key=lambda e: (-e[0], e[1]))

    K = int(data[p]); p += 1
    vis = [0] * (n + 1)
    stamp = 0
    out = []

    for _ in range(K):
        root = int(data[p]); p += 1
        stamp += 1
        path = [root]
        vis[root] = stamp
        cur = root
        while True:
            nxt = -1
            for _, v in adj[cur]:
                if vis[v] != stamp:
                    nxt = v
                    break
            if nxt == -1:
                break
            vis[nxt] = stamp
            path.append(nxt)
            cur = nxt
        out.append("->".join(map(str, path)))

    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
