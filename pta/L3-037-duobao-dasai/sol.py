import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    m = int(data[p]); n = int(data[p + 1]); p += 2

    g = [[0] * (n + 1) for _ in range(m + 1)]
    bx = by = 0
    for i in range(1, m + 1):
        row = g[i]
        for j in range(1, n + 1):
            v = int(data[p]); p += 1
            row[j] = v
            if v == 2:
                by, bx = i, j

    dist = [[-1] * (n + 1) for _ in range(m + 1)]
    dist[by][bx] = 0
    dq = deque([(by, bx)])
    while dq:
        r, c = dq.popleft()
        d = dist[r][c] + 1
        if r > 1 and g[r - 1][c] and dist[r - 1][c] < 0:
            dist[r - 1][c] = d
            dq.append((r - 1, c))
        if r < m and g[r + 1][c] and dist[r + 1][c] < 0:
            dist[r + 1][c] = d
            dq.append((r + 1, c))
        if c > 1 and g[r][c - 1] and dist[r][c - 1] < 0:
            dist[r][c - 1] = d
            dq.append((r, c - 1))
        if c < n and g[r][c + 1] and dist[r][c + 1] < 0:
            dist[r][c + 1] = d
            dq.append((r, c + 1))

    k = int(data[p]); p += 1

    size = m * n + 2
    cnt = [0] * size
    sole = [0] * size
    maxT = 0
    for i in range(1, k + 1):
        x = int(data[p]); y = int(data[p + 1]); p += 2
        t = -1
        if 1 <= x <= n and 1 <= y <= m:
            t = dist[y][x]
        if t < 0:
            continue
        cnt[t] += 1
        sole[t] = i
        if t > maxT:
            maxT = t

    for t in range(maxT + 1):
        if cnt[t] == 1:
            sys.stdout.write("%d %d\n" % (sole[t], t))
            return
    sys.stdout.write("No winner.\n")


main()
