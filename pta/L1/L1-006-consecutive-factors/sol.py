import sys
from math import isqrt


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])

    best = 0
    start = 0
    for i in range(2, isqrt(n) + 1):
        num = 0
        s = n
        j = i
        while s % j == 0 and s != 0:
            s //= j
            num += 1
            j += 1
        if num > best:
            best = num
            start = i

    if best == 0:
        sys.stdout.write("1\n%d" % n)
    else:
        seq = "*".join(str(i) for i in range(start, start + best))
        sys.stdout.write("%d\n%s" % (best, seq))


main()
