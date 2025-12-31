import sys

sys.setrecursionlimit(1_000_000)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    dad = {}
    mom = {}
    sex = {}

    for _ in range(n):
        pid = int(data[pos])
        g = data[pos + 1].decode()
        f = int(data[pos + 2])
        m = int(data[pos + 3])
        pos += 4
        sex[pid] = g
        dad[pid] = f
        mom[pid] = m
        if f != -1 and f not in sex:
            sex[f] = "M"
        if m != -1 and m not in sex:
            sex[m] = "F"

    k = int(data[pos]); pos += 1

    def collect(x, depth, g, stamp, state):
        if x == -1 or depth > 4:
            return
        if stamp.get(x) == g:
            return
        if g == 2 and stamp.get(x) == 1:
            state[0] = True
            return
        stamp[x] = g
        collect(dad.get(x, -1), depth + 1, g, stamp, state)
        collect(mom.get(x, -1), depth + 1, g, stamp, state)

    out = []
    for _ in range(k):
        a = int(data[pos]); b = int(data[pos + 1]); pos += 2
        if sex.get(a) == sex.get(b):
            out.append("Never Mind")
            continue
        stamp = {}
        state = [False]
        collect(a, 0, 1, stamp, state)
        collect(b, 0, 2, stamp, state)
        out.append("No" if state[0] else "Yes")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
