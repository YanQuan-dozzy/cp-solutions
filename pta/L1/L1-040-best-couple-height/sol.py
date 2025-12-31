import struct
import sys

def f32(v):
    return struct.unpack("<f", struct.pack("<f", v))[0]

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    out = []
    p = 1
    for _ in range(n):
        c = data[p].decode()
        h = f32(float(data[p + 1]))
        p += 2
        if c == 'M':
            out.append("%.2f" % (h / 1.09))
        else:
            out.append("%.2f" % (h * 1.09))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))

main()
