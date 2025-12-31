import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    p = 1
    while p * 2 <= n:
        p *= 2
    sys.stdout.write("%d\n" % p)


main()
