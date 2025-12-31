import sys

INF = 4 * 10 ** 18


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    gender = [0] * (n + 1)          # 0 女 1 男
    d = [[INF] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        d[i][i] = 0

    p = 1
    for i in range(1, n + 1):
        gender[i] = 1 if data[p] == b'M' else 0
        k = int(data[p + 1])
        p += 2
        di = d[i]
        for _ in range(k):
            v, w = data[p].split(b':')
            v = int(v)
            w = int(w)
            p += 1
            if w < di[v]:
                di[v] = w

    # Floyd：整行用列表推导式批量松弛，避免三层纯 Python 循环
    for k in range(1, n + 1):
        dk = d[k]
        for i in range(1, n + 1):
            dik = d[i][k]
            if dik >= INF:
                continue
            di = d[i]
            di[:] = [a if a <= dik + b else dik + b for a, b in zip(di, dk)]

    mx = [0] * (n + 1)
    for x in range(1, n + 1):
        m = 0
        gx = gender[x]
        for y in range(1, n + 1):
            if gender[y] == gx:
                continue
            dxy = d[y][x]
            if dxy >= INF:
                m = INF
                break
            if dxy > m:
                m = dxy
        mx[x] = m

    lines = []
    for g in (0, 1):
        best = INF
        for x in range(1, n + 1):
            if gender[x] == g and mx[x] < best:
                best = mx[x]
        lines.append(" ".join(str(x) for x in range(1, n + 1)
                              if gender[x] == g and mx[x] == best))
    sys.stdout.write("\n".join(lines) + "\n")


main()
