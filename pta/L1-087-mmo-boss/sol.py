import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, m, q = int(data[0]), int(data[1]), int(data[2])

    rows = set()
    cols = set()
    p = 3
    for _ in range(q):
        t = int(data[p])
        c = int(data[p + 1])
        p += 2
        if t == 0:
            rows.add(c)
        else:
            cols.add(c)

    r = len(rows)
    c = len(cols)
    dangerous = r * m + c * n - r * c
    sys.stdout.write("%d\n" % (n * m - dangerous))


if __name__ == "__main__":
    main()
