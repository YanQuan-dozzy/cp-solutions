import struct
import sys


def f32(x):
    """把 Python double 收窄到 C 的 float，保证与 C++ 的 float 运算逐位一致。"""
    return struct.unpack("<f", struct.pack("<f", x))[0]


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    t = f32(float(data[0]))
    s = f32(float(data[1]))
    a = f32(t / f32(s * s))
    sys.stdout.write("%.1f\n%s" % (a, "PANG" if a > 25 else "Hai Xing"))


if __name__ == "__main__":
    main()
