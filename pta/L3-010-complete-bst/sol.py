import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    val = [0] * (n + 1)
    lc = [0] * (n + 1)
    rc = [0] * (n + 1)

    root = 0
    cnt = 0
    for x in a:
        cnt += 1
        val[cnt] = x
        if root == 0:
            root = cnt
            continue
        u = root
        while True:
            if x > val[u]:
                if lc[u]:
                    u = lc[u]
                else:
                    lc[u] = cnt
                    break
            else:
                if rc[u]:
                    u = rc[u]
                else:
                    rc[u] = cnt
                    break

    out = []
    max_idx = 0
    dq = deque([(root, 1)])
    while dq:
        u, idx = dq.popleft()
        out.append(str(val[u]))
        if idx > max_idx:
            max_idx = idx
        if lc[u]:
            dq.append((lc[u], idx * 2))
        if rc[u]:
            dq.append((rc[u], idx * 2 + 1))

    sys.stdout.write(" ".join(out) + "\n")
    sys.stdout.write("YES\n" if max_idx == n else "NO\n")


main()
