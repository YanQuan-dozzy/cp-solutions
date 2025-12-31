import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    a = [float(data[p + i]) for i in range(n)]
    p += n
    e = [0] * n
    total = 0.0
    while p + 1 < len(data):
        b = int(data[p]); c = int(data[p + 1]); p += 2
        if b == 0:
            break
        total += a[b - 1] * c
        e[b - 1] += c
    out = ["%d" % v for v in e]
    out.append("%.2f" % total)
    sys.stdout.write("\n".join(out))


main()
