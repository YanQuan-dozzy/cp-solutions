import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    pos = 1

    fa = list(range(n + 1))
    first = [0] * 1001

    def find(x):
        while fa[x] != x:
            fa[x] = fa[fa[x]]
            x = fa[x]
        return x

    def union(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            fa[ra] = rb

    for i in range(1, n + 1):
        k = int(data[pos][:-1])             # "3:" -> 3
        pos += 1
        for _ in range(k):
            h = int(data[pos])
            pos += 1
            if first[h] == 0:
                first[h] = i
            else:
                union(i, first[h])

    cnt = [0] * (n + 1)
    for i in range(1, n + 1):
        cnt[find(i)] += 1

    sz = sorted((c for c in cnt[1:] if c > 0), reverse=True)
    sys.stdout.write(str(len(sz)) + "\n")
    sys.stdout.write(" ".join(map(str, sz)) + "\n")


main()
