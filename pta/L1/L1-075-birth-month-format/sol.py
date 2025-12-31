import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    if n > 10000:
        y, m = n // 100, n % 100
    elif n // 100 < 22:
        y, m = n // 100 + 2000, n % 100
    else:
        y, m = n // 100 + 1900, n % 100
    sys.stdout.write("%d-%02d" % (y, m))


if __name__ == "__main__":
    main()
