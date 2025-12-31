import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    w = int(data[0])
    p = int(data[1])
    ans = 20000000.0 / (9.8 * w * p)
    sys.stdout.write("%.3f\n" % ans)


main()
