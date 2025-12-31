import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    n, m, k = int(data[0]), int(data[1]), int(data[2])

    vals = [0] * (n * m)
    p = 3
    for i in range(n):
        for j in range(m):
            vals[i * m + j] = int(data[p])
            p += 1

    cells = [(vals[i * m + j], i, j, i * m + j) for i in range(n) for j in range(m)]
    cells.sort(key=lambda c: (-c[0], c[3]))

    row_removed = [False] * n
    col_removed = [False] * m

    pos = 0
    for _ in range(k):
        while pos < len(cells) and (row_removed[cells[pos][1]] or col_removed[cells[pos][2]]):
            pos += 1
        if pos >= len(cells):
            break
        row_removed[cells[pos][1]] = True
        col_removed[cells[pos][2]] = True
        pos += 1

    out = []
    for i in range(n):
        if row_removed[i]:
            continue
        line = [str(vals[i * m + j]) for j in range(m) if not col_removed[j]]
        out.append(" ".join(line))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
