import sys


def go(a):
    out = []
    for i in range(1, len(a)):
        if (a[i] - 48) % 2 == (a[i - 1] - 48) % 2:
            out.append(a[i] if a[i] > a[i - 1] else a[i - 1])
    return bytes(out)


def main():
    lines = sys.stdin.buffer.read().splitlines()
    a = lines[0] if lines else b""
    b = lines[1] if len(lines) > 1 else b""

    x = go(a)
    y = go(b)

    out = [x]
    if x != y:
        out.append(y)
    sys.stdout.buffer.write(b"\n".join(out) + b"\n")


if __name__ == "__main__":
    main()
