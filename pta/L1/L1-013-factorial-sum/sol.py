import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])

    s = 1
    total = 0
    for i in range(1, n + 1):
        s *= i
        total += s
    sys.stdout.write("%d" % total)


main()
