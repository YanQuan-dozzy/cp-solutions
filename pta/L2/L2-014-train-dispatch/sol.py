import sys
from bisect import bisect_left


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    tails = []
    for i in range(1, n + 1):
        x = int(data[i])
        j = bisect_left(tails, x)
        if j == len(tails):
            tails.append(x)
        else:
            tails[j] = x
    sys.stdout.write("%d\n" % len(tails))


main()
