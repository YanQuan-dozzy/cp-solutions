import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 4:
        return
    n = int(data[0])
    x = data[1].decode()
    m = int(data[2])
    k = int(data[3])
    if n == k:
        out = "mei you mai %s de\n" % x
    elif m == k:
        out = "kan dao le mai %s de\n" % x
    else:
        out = "wang le zhao mai %s de\n" % x
    sys.stdout.write(out)


main()
