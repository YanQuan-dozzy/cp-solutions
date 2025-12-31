import sys


def main():
    data = sys.stdin.buffer.read().split()
    a, b = int(data[0]), int(data[1])
    t = a + b
    sys.stdout.write("%d\n%d\n%d\n%d\n" % (t - 16, t - 3, t - 1, t))


if __name__ == "__main__":
    main()
