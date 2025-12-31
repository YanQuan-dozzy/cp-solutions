import sys


def main():
    data = sys.stdin.buffer.read().split()
    a, b, c = int(data[0]), int(data[1]), int(data[2])
    sys.stdout.write(str(a * b * c))


if __name__ == "__main__":
    main()
