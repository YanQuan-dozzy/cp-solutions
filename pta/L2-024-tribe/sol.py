import sys

MAX_ID = 10000


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    parent = list(range(MAX_ID + 1))
    present = bytearray(MAX_ID + 1)

    def find(x):
        r = x
        while parent[r] != r:
            r = parent[r]
        while parent[x] != r:
            parent[x], x = r, parent[x]
        return r

    for _ in range(n):
        k = int(data[pos]); pos += 1
        first = 0
        for j in range(k):
            p = int(data[pos]); pos += 1
            present[p] = 1
            if j == 0:
                first = p
            else:
                ra, rb = find(first), find(p)
                if ra != rb:
                    parent[ra] = rb

    total = 0
    tribes = 0
    for i in range(1, MAX_ID + 1):
        if present[i]:
            total += 1
            if find(i) == i:
                tribes += 1

    q = int(data[pos]); pos += 1
    out = ["%d %d" % (total, tribes)]
    for _ in range(q):
        a = int(data[pos]); b = int(data[pos + 1]); pos += 2
        out.append("Y" if find(a) == find(b) else "N")
    sys.stdout.write("\n".join(out) + "\n")


main()
