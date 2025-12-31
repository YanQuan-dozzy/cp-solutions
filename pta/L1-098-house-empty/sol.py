import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    a = int(data[0]); b = int(data[1])
    sys.stdout.write("%d\n" % (b - a))


main()
