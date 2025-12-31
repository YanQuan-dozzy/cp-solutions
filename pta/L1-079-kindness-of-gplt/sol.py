import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    cnt = {}
    lo, hi = 1000001, -1
    for i in range(1, n + 1):
        v = int(data[i])
        cnt[v] = cnt.get(v, 0) + 1
        if v < lo:
            lo = v
        if v > hi:
            hi = v
    sys.stdout.write("%d %d\n%d %d\n" % (lo, cnt[lo], hi, cnt[hi]))


if __name__ == "__main__":
    main()
