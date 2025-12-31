import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = sorted(int(x) for x in data[1:1 + n])

    n2 = n // 2
    n1 = n - n2
    sum_low = sum(a[:n2])
    sum_high = sum(a[n2:])

    out = [
        "Outgoing #: %d" % n1,
        "Introverted #: %d" % n2,
        "Diff = %d" % (sum_high - sum_low),
    ]
    sys.stdout.write("\n".join(out) + "\n")


main()
