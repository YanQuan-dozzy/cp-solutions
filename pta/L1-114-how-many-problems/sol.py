import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    sys.stdout.write("%d\n" % (n * 15))


main()
