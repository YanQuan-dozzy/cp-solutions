import struct
import sys


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def main():
    data = sys.stdin.buffer.read().split()
    bz1 = f32(float(data[0]))
    sx = f32(float(data[1]))
    bz2 = f32(float(data[2]))
    sx = f32(2.455) if sx == 0.0 else f32(1.26)
    jx = f32(bz1 * sx)
    sys.stdout.write("%.2f %s" % (jx, "^_^" if jx < bz2 else "T_T"))


if __name__ == "__main__":
    main()
