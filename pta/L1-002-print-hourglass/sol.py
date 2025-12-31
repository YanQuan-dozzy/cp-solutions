import sys
from math import isqrt


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    num = int(data[0])
    ch = data[1].decode()

    h = isqrt((num + 1) // 2)
    out = []
    for i in range(h):
        out.append(" " * i + ch * (2 * (h - i) - 1) + "\n")
    for i in range(1, h):
        out.append(" " * (h - i - 1) + ch * (2 * (i + 1) - 1) + "\n")
    out.append("%d" % (num - (2 * h * h - 1)))
    sys.stdout.write("".join(out))


main()
