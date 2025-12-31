import sys


def main():
    data = sys.stdin.buffer.read().split(b":")
    if len(data) < 2:
        return
    h = int(data[0])
    m = int(data[1])

    if 12 < h < 24:
        h %= 12
        n = h if m == 0 else h + 1
        sys.stdout.write("Dang" * n)
    else:
        sys.stdout.write("Only %02d:%02d.  Too early to Dang." % (h, m))


main()
