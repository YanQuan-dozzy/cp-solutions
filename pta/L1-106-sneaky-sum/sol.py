import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    a, b, c = int(data[0]), int(data[1]), int(data[2])
    sys.stdout.write("%d\n" % (a + b + c))


main()
