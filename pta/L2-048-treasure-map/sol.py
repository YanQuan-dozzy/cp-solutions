import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    m = int(data[1])
    g = [bytearray(data[2 + i]) for i in range(n)]

    islands = 0
    treasure = 0
    ZERO = ord('0')
    TWO = ord('2')

    for si in range(n):
        row = g[si]
        for sj in range(m):
            if row[sj] == ZERO:
                continue
            islands += 1
            has = row[sj] >= TWO
            row[sj] = ZERO
            q = [si * m + sj]
            head = 0
            while head < len(q):
                cur = q[head]
                head += 1
                i, j = divmod(cur, m)
                if i > 0:
                    r = g[i - 1]
                    if r[j] != ZERO:
                        if r[j] >= TWO:
                            has = True
                        r[j] = ZERO
                        q.append((i - 1) * m + j)
                if i + 1 < n:
                    r = g[i + 1]
                    if r[j] != ZERO:
                        if r[j] >= TWO:
                            has = True
                        r[j] = ZERO
                        q.append((i + 1) * m + j)
                r = g[i]
                if j > 0 and r[j - 1] != ZERO:
                    if r[j - 1] >= TWO:
                        has = True
                    r[j - 1] = ZERO
                    q.append(i * m + j - 1)
                if j + 1 < m and r[j + 1] != ZERO:
                    if r[j + 1] >= TWO:
                        has = True
                    r[j + 1] = ZERO
                    q.append(i * m + j + 1)
            if has:
                treasure += 1

    sys.stdout.write("%d %d\n" % (islands, treasure))


main()
