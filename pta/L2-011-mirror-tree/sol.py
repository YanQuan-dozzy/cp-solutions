import sys

sys.setrecursionlimit(1_000_000)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    ino = [int(x) for x in data[1:1 + n]]
    pre = [int(x) for x in data[1 + n:1 + 2 * n]]

    pos = {v: i for i, v in enumerate(ino)}
    lc = {}
    rc = {}

    def build(pre_l, pre_r, in_l, in_r):
        if pre_l > pre_r:
            return -1
        root = pre[pre_l]
        mid = pos[root]
        left_size = mid - in_l
        lc[root] = build(pre_l + 1, pre_l + left_size, in_l, mid - 1)
        rc[root] = build(pre_l + left_size + 1, pre_r, mid + 1, in_r)
        return root

    root = build(0, n - 1, 0, n - 1)

    from collections import deque

    order = []
    q = deque([root])
    while q:
        u = q.popleft()
        order.append(u)
        r = rc.get(u, -1)
        l = lc.get(u, -1)
        if r != -1:
            q.append(r)
        if l != -1:
            q.append(l)
    sys.stdout.write(" ".join(map(str, order)) + "\n")


main()
