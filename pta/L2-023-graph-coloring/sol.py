import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    v = int(data[pos]); pos += 1
    e = int(data[pos]); pos += 1
    k = int(data[pos]); pos += 1

    edges = []
    for _ in range(e):
        edges.append((int(data[pos]), int(data[pos + 1])))
        pos += 2

    n = int(data[pos]); pos += 1
    out = []
    for _ in range(n):
        col = [0] * (v + 1)
        for i in range(1, v + 1):
            col[i] = int(data[pos]); pos += 1
        ok = len(set(col[1:])) == k
        if ok:
            for a, b in edges:
                if col[a] == col[b]:
                    ok = False
                    break
        out.append("Yes" if ok else "No")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
