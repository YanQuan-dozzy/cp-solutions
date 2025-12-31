import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, k, m = int(data[0]), int(data[1]), int(data[2])
    sys.stdout.write(str(n - m * k))


if __name__ == "__main__":
    main()
