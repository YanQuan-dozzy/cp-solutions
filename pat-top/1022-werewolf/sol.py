import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    L = int(data[2])
    stmt = [0] * (n + 1)
    for i in range(1, n + 1):
        stmt[i] = int(data[3 + i - 1])

    a = [0] * (n + 1)
    b = [0] * (n + 1)
    c = [0] * (n + 1)
    B = 0
    for i in range(1, n + 1):
        t = abs(stmt[i])
        if stmt[i] > 0:
            a[t] += 1
        else:
            b[t] += 1
    for v in range(1, n + 1):
        c[v] = a[v] - b[v]
        B += b[v]

    target = L - B
    OFF = 10005
    WID = 2 * OFF + 1

    # g[i][k] = bitset：用前 i 个人选 k 个狼、c 之和能否达到各偏移值
    g = [[0] * (m + 1) for _ in range(n + 1)]
    g[0][0] = 1 << OFF
    for i in range(1, n + 1):
        for k in range(0, m + 1):
            g[i][k] = g[i - 1][k]
        for k in range(1, m + 1):
            if c[i] >= 0:
                g[i][k] |= g[i - 1][k - 1] << c[i]
            else:
                g[i][k] |= g[i - 1][k - 1] >> (-c[i])

    if target + OFF < 0 or target + OFF >= WID or not (g[n][m] >> (target + OFF)) & 1:
        sys.stdout.write("No Solution\n")
        return

    chosen = []

    def ok_set(W):
        is_wolf = [False] * (n + 1)
        for w in W:
            is_wolf[w] = True
        liar_wolf = 0
        for w in W:
            t = abs(stmt[w])
            claim_wolf = stmt[w] < 0
            truth = (is_wolf[t] == claim_wolf)
            if not truth:
                liar_wolf += 1
        return 1 <= liar_wolf <= m - 1

    found = False

    def dfs(v, k, tgt, W):
        nonlocal found
        if found:
            return
        if k == 0:
            if tgt == 0 and ok_set(W):
                found = True
                chosen[:] = W[:]
            return
        if v == 0:
            return
        nt = tgt - c[v]
        if 0 <= nt + OFF < WID and (g[v - 1][k - 1] >> (nt + OFF)) & 1:
            W.append(v)
            dfs(v - 1, k - 1, nt, W)
            W.pop()
            if found:
                return
        if 0 <= tgt + OFF < WID and (g[v - 1][k] >> (tgt + OFF)) & 1:
            dfs(v - 1, k, tgt, W)

    dfs(n, m, target, [])
    if not found:
        sys.stdout.write("No Solution\n")
        return
    sys.stdout.write(" ".join(map(str, chosen)) + "\n")


main()
