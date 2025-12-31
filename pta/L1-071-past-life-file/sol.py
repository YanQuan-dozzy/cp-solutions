import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    out = []
    for i in range(m):
        s = data[2 + i]
        v = 0
        for ch in s[:n]:
            v = v * 2 + (1 if ch == 110 else 0)
        out.append(str(v + 1))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
