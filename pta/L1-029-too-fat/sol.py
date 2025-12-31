import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    h = int(data[0])
    v = ((h - 100) * 0.9) * 2
    sys.stdout.write("%.1f" % v)


main()
