import struct
import sys


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = f32(float(data[1]))
    out = []
    for i in range(n):
        price = f32(float(data[2 + i]))
        if price < m:
            out.append("On Sale! %.1f" % price)
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
