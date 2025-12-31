import sys
from array import array

LOG = 18


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    given = [b""] * (n + 1)
    sur = [b""] * (n + 1)
    gender = bytearray(n + 1)
    par = [0] * (n + 1)
    idof = {}

    for i in range(1, n + 1):
        g = data[pos]
        s = data[pos + 1]
        pos += 2
        given[i] = g
        sur[i] = s
        idof[g] = i
        if len(s) >= 4 and s.endswith(b"sson"):
            gender[i] = 1
        elif len(s) >= 7 and s.endswith(b"sdottir"):
            gender[i] = 0
        else:
            gender[i] = 1 if s[-1:] == b"m" else 0

    for i in range(1, n + 1):
        s = sur[i]
        if len(s) >= 4 and s.endswith(b"sson"):
            par[i] = idof.get(s[:-4], 0)
        elif len(s) >= 7 and s.endswith(b"sdottir"):
            par[i] = idof.get(s[:-7], 0)

    dep = [-1] * (n + 1)
    for i in range(1, n + 1):
        if dep[i] >= 0:
            continue
        path = []
        u = i
        while u != 0 and dep[u] < 0:
            path.append(u)
            u = par[u]
        d = -1 if u == 0 else dep[u]
        for k in range(len(path) - 1, -1, -1):
            d += 1
            dep[path[k]] = d

    up = [array('i', bytes(4 * (n + 1))) for _ in range(LOG)]
    row0 = up[0]
    for i in range(1, n + 1):
        row0[i] = par[i]
    for k in range(1, LOG):
        prev = up[k - 1]
        cur = up[k]
        for i in range(1, n + 1):
            cur[i] = prev[prev[i]]

    def lift(x, d):
        k = 0
        while d:
            if d & 1:
                x = up[k][x]
            d >>= 1
            k += 1
        return x

    def is_ancestor(a, b):
        if a == 0 or b == 0:
            return False
        if dep[a] > dep[b]:
            return False
        return lift(b, dep[b] - dep[a]) == a

    m = int(data[pos]); pos += 1
    out = []
    for _ in range(m):
        g1 = data[pos]; g2 = data[pos + 2]
        pos += 4
        i1 = idof.get(g1, 0)
        i2 = idof.get(g2, 0)
        if not i1 or not i2:
            out.append("NA")
            continue
        if gender[i1] == gender[i2]:
            out.append("Whatever")
            continue
        no = False
        x = i1
        for _d in range(4):
            if x == 0:
                break
            if is_ancestor(x, i2):
                no = True
                break
            x = par[x]
        if not no:
            y = i2
            for _d in range(4):
                if y == 0:
                    break
                if is_ancestor(y, i1):
                    no = True
                    break
                y = par[y]
        out.append("No" if no else "Yes")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
