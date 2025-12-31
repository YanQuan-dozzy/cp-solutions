import sys


def main():
    data = sys.stdin.buffer.read()
    s = data.split(b"\n")[0].strip()
    n = len(s)

    f0, f1, f2, f3 = 1, 0, 0, 0
    lastpos = [-1] * 26
    lastrow = [(0, 0, 0, 0)] * 26

    for idx in range(n):
        c = s[idx] - 97
        q = lastpos[c]
        p0, p1, p2, p3 = f0, f1, f2, f3
        i = idx + 1

        n0 = p0
        n1 = p1 + p0
        if q >= 0:
            k = q - i + 2
            if 0 <= k <= 3:
                n1 -= lastrow[c][k]
        n2 = p2 + p1
        if q >= 0:
            k = q - i + 3
            if 0 <= k <= 3:
                n2 -= lastrow[c][k]
        n3 = p3 + p2
        if q >= 0:
            k = q - i + 4
            if 0 <= k <= 3:
                n3 -= lastrow[c][k]

        if i < 1:
            n1 = 0
        if i < 2:
            n2 = 0
        if i < 3:
            n3 = 0

        f0, f1, f2, f3 = n0, n1, n2, n3
        lastpos[c] = idx
        lastrow[c] = (p0, p1, p2, p3)

    ans = f0
    if n >= 1:
        ans += f1
    if n >= 2:
        ans += f2
    if n >= 3:
        ans += f3
    sys.stdout.write(str(ans) + "\n")


main()
