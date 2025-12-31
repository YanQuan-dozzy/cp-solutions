import struct
import sys


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    acc = 0.0
    for i in range(1, n + 1):
        b = f32(float(data[i]))
        acc = f32(acc + f32(1.0 / b))
    acc = f32(acc / f32(float(n)))
    acc = f32(1.0 / acc)
    sys.stdout.write("%.2f" % acc)


if __name__ == "__main__":
    main()
