import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    day = int(data[0])
    if day < 6:
        sys.stdout.write("%d" % (day + 2))
    else:
        sys.stdout.write("%d" % (day + 2 - 7))


main()
