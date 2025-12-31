import struct
import sys

def f32(v):
    return struct.unpack("<f", struct.pack("<f", v))[0]

def main():
    data = sys.stdin.buffer.read().split()
    a = int(data[0]); b = int(data[1])
    if b == 0:
        sys.stdout.write("%d/%d=Error" % (a, b))
        return
    x = f32(1.0 * a / b)
    if b < 0:
        sys.stdout.write("%d/(%d)=%.2f" % (a, b, x))
    else:
        sys.stdout.write("%d/%d=%.2f" % (a, b, x))

main()
