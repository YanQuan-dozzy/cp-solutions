import sys

sys.setrecursionlimit(1_000_000)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    post = [int(x) for x in data[1:1 + n]]
    ino = [int(x) for x in data[1 + n:1 + 2 * n]]

    lc = []
    rc = []
    val = []

    def build(pl, pr, il, ir):
        if pl > pr:
            return -1
        root = post[pr]
        k = il
        while ino[k] != root:
            k += 1
        left_len = k - il
        node = len(val)
        val.append(root)
        lc.append(-1)
        rc.append(-1)
        lc[node] = build(pl, pl + left_len - 1, il, k - 1)
        rc[node] = build(pl + left_len, pr - 1, k + 1, ir)
        return node

    root = build(0, n - 1, 0, n - 1)

    from collections import deque

    order = []
    q = deque([root])
    while q:
        u = q.popleft()
        if u < 0:
            continue
        order.append(val[u])
        if lc[u] >= 0:
            q.append(lc[u])
        if rc[u] >= 0:
            q.append(rc[u])
    sys.stdout.write(" ".join(map(str, order)) + "\n")


main()
