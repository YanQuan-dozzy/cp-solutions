import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    rows = [data[1 + i].decode() for i in range(n)]

    edge = [[False] * n for _ in range(n)]
    for i in range(n):
        ri = rows[i]
        for j in range(n):
            if i != j and (ri[j] == 'W' or rows[j][i] == 'L'):
                edge[i][j] = True

    FULL = (1 << n) - 1
    # G[mask]：位 v 为 1 表示「已访问 mask、当前在 v」能把剩余点走完并回到 0
    G = [0] * (1 << n)

    gm = 0
    for last in range(n):
        if last != 0 and edge[last][0]:
            gm |= 1 << last
    G[FULL] = gm

    pred = [0] * n
    for v in range(n):
        m = 0
        for u in range(n):
            if edge[u][v]:
                m |= 1 << u
        pred[v] = m

    for mask in range(FULL - 1, 0, -1):
        rem = FULL ^ mask
        acc = 0
        r = rem
        while r:
            b = r & -r
            v = b.bit_length() - 1
            if (G[mask | b] >> v) & 1:
                acc |= pred[v]
            r ^= b
        G[mask] = acc & mask

    if not ((G[1] >> 0) & 1):
        sys.stdout.write("No Solution\n")
        return

    ans = [1]
    mask = 1
    last = 0
    for _ in range(1, n):
        pick = -1
        for v in range(n):
            if (mask >> v) & 1:
                continue
            if edge[last][v] and ((G[mask | (1 << v)] >> v) & 1):
                pick = v
                break
        if pick < 0:
            sys.stdout.write("No Solution\n")
            return
        ans.append(pick + 1)
        mask |= 1 << pick
        last = pick

    sys.stdout.write(" ".join(map(str, ans)) + "\n")


main()
