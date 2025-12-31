import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    if n <= 0:
        return
    a = [int(v) for v in data[1:1 + n]]

    total = sum(a)
    mx = max(a)
    mn = min(a)
    avg = total // n

    sys.stdout.write("%d %d %d\n" % (mx, mn, avg))

    avgd = total / n
    hits = [str(i + 1) for i in range(n) if a[i] > 2.9 * avgd]
    sys.stdout.write((" ".join(hits) if hits else "Normal") + "\n")


main()
