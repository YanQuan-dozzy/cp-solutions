import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    b = int(data[p]); n = int(data[p + 1]); m = int(data[p + 2]); k = int(data[p + 3])
    p += 4

    INF = 1000000000
    distCost = [[INF] * (n + 1) for _ in range(n + 1)]
    distMood = [[0] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        distCost[i][i] = 0

    for _ in range(m):
        u = int(data[p]); v = int(data[p + 1]); w = int(data[p + 2]); h = int(data[p + 3])
        p += 4
        if w < distCost[u][v] or (w == distCost[u][v] and h > distMood[u][v]):
            distCost[u][v] = w
            distCost[v][u] = w
            distMood[u][v] = h
            distMood[v][u] = h

    query = [int(x) for x in data[p:p + k]]

    for mid in range(1, n + 1):
        dm = distCost[mid]
        hm = distMood[mid]
        for i in range(1, n + 1):
            if i == mid:
                continue
            dim = distCost[i][mid]
            if dim > b:
                continue
            him = distMood[i][mid]
            di = distCost[i]
            hi = distMood[i]
            remain = b - dim
            for j in range(i + 1, n + 1):
                if j == mid:
                    continue
                dmj = dm[j]
                if dmj > remain:
                    continue
                nd = dim + dmj
                nh = him + hm[j]
                if nd < di[j] or (nd == di[j] and nh > hi[j]):
                    di[j] = nd
                    hi[j] = nh
                    distCost[j][i] = nd
                    distMood[j][i] = nh

    out = []
    for s in query:
        row = distCost[s]
        reachable = [v for v in range(1, n + 1) if v != s and row[v] <= b]
        if not reachable:
            out.append("T_T")
            continue
        out.append(" ".join(map(str, reachable)))
        best = 0
        for v in reachable:
            mv = distMood[s][v]
            if mv > best:
                best = mv
        out.append(" ".join(str(v) for v in reachable if distMood[s][v] == best))

    sys.stdout.write("\n".join(out) + "\n")


main()
