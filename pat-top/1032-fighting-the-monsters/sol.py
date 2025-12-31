import sys


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    N = int(data[idx]); idx += 1
    M = int(data[idx]); idx += 1
    es = []
    for i in range(M):
        u = int(data[idx]); idx += 1
        v = int(data[idx]); idx += 1
        power = int(data[idx]); idx += 1
        weapon = int(data[idx]); idx += 1
        es.append((power, -weapon, i + 1, u, v))
    es.sort()

    parent = list(range(N))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    sp = sw = 0
    picked = []
    for power, nw, mid, u, v in es:
        a, b = find(u), find(v)
        if a != b:
            parent[a] = b
            sp += power
            sw += -nw
            picked.append(mid)
    picked.sort()
    sys.stdout.write(f"{sp} {sw}\n")
    sys.stdout.write(" ".join(map(str, picked)) + "\n")


main()
