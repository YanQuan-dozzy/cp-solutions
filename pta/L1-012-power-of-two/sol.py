import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    v = 1
    for _ in range(n):
        v *= 2
    sys.stdout.write("2^%d = %d" % (n, v))


main()
