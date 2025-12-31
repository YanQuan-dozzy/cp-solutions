import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1
    k = int(data[pos]); pos += 1

    par = list(range(n + 1))

    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x

    def unite(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            par[ra] = rb

    enemy = set()
    for _ in range(m):
        a = int(data[pos]); b = int(data[pos + 1]); rel = int(data[pos + 2])
        pos += 3
        if rel == 1:
            unite(a, b)
        else:
            enemy.add((a, b))
            enemy.add((b, a))

    out = []
    for _ in range(k):
        a = int(data[pos]); b = int(data[pos + 1]); pos += 2
        same = find(a) == find(b)
        if (a, b) in enemy:
            out.append("OK but..." if same else "No way")
        else:
            out.append("No problem" if same else "OK")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
