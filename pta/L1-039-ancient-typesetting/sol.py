import sys

def main():
    raw = sys.stdin.buffer.read()
    nl = raw.find(b"\n")
    if nl < 0:
        n = int(raw.split()[0])
        line = b""
    else:
        n = int(raw[:nl].split()[0])
        rest = raw[nl + 1:]
        eol = rest.find(b"\n")
        line = rest if eol < 0 else rest[:eol]
    if line.endswith(b"\r"):
        line = line[:-1]

    m = len(line)
    h = (m - 1) // n if m else 0
    cols = [bytearray(n) for _ in range(h + 1)]
    for idx, ch in enumerate(line):
        cols[idx // n][idx % n] = ch

    out = bytearray()
    for i in range(n):
        for j in range(h, -1, -1):
            v = cols[j][i]
            out.append(v if v else 0x20)
        out.append(0x0A)
    sys.stdout.buffer.write(bytes(out))

main()
