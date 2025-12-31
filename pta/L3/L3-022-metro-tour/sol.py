import sys

INF = 1000000000


def main():
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    lines = data.split("\n")
    idx = 0

    def next_nonblank():
        nonlocal idx
        while idx < len(lines):
            ln = lines[idx]
            idx += 1
            if ln.strip():
                return ln
        return ""

    first_line = next_nonblank().split()
    if not first_line:
        return
    n, m, k = int(first_line[0]), int(first_line[1]), int(first_line[2])

    dist = [[INF] * n for _ in range(n)]
    for i in range(n):
        dist[i][i] = 0
    is_end = [False] * n

    for _ in range(m):
        ln = next_nonblank()
        if not ln:
            break
        toks = list(map(int, ln.split()))
        first = toks[0] - 1
        prev = first
        last = first
        p = 1
        while p + 1 < len(toks):
            w = toks[p]
            cur = toks[p + 1] - 1
            if w < dist[prev][cur]:
                dist[prev][cur] = w
                dist[cur][prev] = w
            prev = cur
            last = cur
            p += 2
        is_end[first] = True
        is_end[last] = True

    # Floyd
    for kk in range(n):
        dk = dist[kk]
        for i in range(n):
            dik = dist[i][kk]
            if dik == INF:
                continue
            di = dist[i]
            for j in range(n):
                nd = dik + dk[j]
                if nd < di[j]:
                    di[j] = nd

    reach = [0] * n
    for u in range(n):
        du = dist[u]
        ordv = [v for v in range(n) if du[v] != INF]
        ordv.sort(key=du.__getitem__)

        reach[u] |= 1 << u

        l = 0
        cnt = len(ordv)
        while l < cnt:
            r = l
            fare = 2 + du[ordv[l]] // k
            while r < cnt and 2 + du[ordv[r]] // k == fare:
                r += 1
            mx = du[ordv[r - 1]]
            for t in range(l, r):
                v = ordv[t]
                if du[v] == mx or is_end[v]:
                    reach[u] |= 1 << v
            l = r

    # 传递闭包
    for kk in range(n):
        rk = reach[kk]
        bit = 1 << kk
        for i in range(n):
            if reach[i] & bit:
                reach[i] |= rk

    q = int(next_nonblank().strip())
    out = []
    for _ in range(q):
        s = int(next_nonblank().strip()) - 1
        rs = reach[s]
        out.append(" ".join(str(v + 1) for v in range(n) if (rs >> v) & 1))
    sys.stdout.write("\n".join(out) + "\n")


main()
