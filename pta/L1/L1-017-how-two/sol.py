import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    s = data[0].decode()

    length = len(s)
    p1 = 1.5 if s[0] == "-" else 1.0
    p2 = 2.0 if (ord(s[-1]) - 48) % 2 == 0 else 1.0
    cnt = s.count("2")

    if p1 == 1.0:
        pct = 1.0 * cnt / length * p1 * p2 * 100
    else:
        pct = 1.0 * cnt / (length - 1) * p1 * p2 * 100
    sys.stdout.write("%.2f%%" % pct)


main()
