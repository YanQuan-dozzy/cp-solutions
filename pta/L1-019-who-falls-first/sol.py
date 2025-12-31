import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    p = 0
    A = int(data[p]); p += 1
    B = int(data[p]); p += 1
    l = int(data[p]); p += 1

    x = y = 0
    out = []
    for _ in range(l):
        a1 = int(data[p]); a2 = int(data[p + 1])
        b1 = int(data[p + 2]); b2 = int(data[p + 3])
        p += 4
        s = a1 + b1
        if a2 == s and b2 != s:
            x += 1
            if x == A + 1:
                out.append("A\n%d" % y)
                break
        if b2 == s and a2 != s:
            y += 1
            if y == B + 1:
                out.append("B\n%d" % x)
                break
    sys.stdout.write("".join(out))


main()
