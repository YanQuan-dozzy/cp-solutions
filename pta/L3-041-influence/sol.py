import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); m = int(data[p + 1]); p += 2
    nm = n * m
    s = [int(x) for x in data[p:p + nm]]

    def ssq(t):
        return t * (t + 1) * (2 * t + 1) // 6

    def s1(a, b):
        return (a + b) * (b - a + 1) // 2

    def P(u, v, T):
        if u > v:
            u, v = v, u
        res = ssq(u)
        res += u * s1(u + 1, v)
        res += u * v * (T - v)
        return res

    def M(x, T):
        return x * (x + 1) // 2 + x * (T - x)

    out = []
    idx = 0
    for i in range(n):
        L = i
        R = n - 1 - i
        row = []
        for j in range(m):
            Lc = j
            Rc = m - 1 - j
            T = L
            if R > T:
                T = R
            if Lc > T:
                T = Lc
            if Rc > T:
                T = Rc
            Nt = T + 1

            sumfg = (Nt
                     + M(L, T) + M(R, T) + M(Lc, T) + M(Rc, T)
                     + P(L, Lc, T) + P(L, Rc, T) + P(R, Lc, T) + P(R, Rc, T))

            distSum = Nt * nm - sumfg
            row.append(str(s[idx] * distSum))
            idx += 1
        out.append(" ".join(row))

    sys.stdout.write("\n".join(out) + "\n")


main()
