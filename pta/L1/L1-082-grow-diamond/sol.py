import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    sys.stdout.write(str(n // m))


if __name__ == "__main__":
    main()
