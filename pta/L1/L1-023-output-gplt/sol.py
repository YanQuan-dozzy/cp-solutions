import sys


def main():
    s = sys.stdin.buffer.read().decode("utf-8", "replace")
    g = p = l = t = 0
    for ch in s:
        if ch in "Gg":
            g += 1
        elif ch in "Pp":
            p += 1
        elif ch in "Ll":
            l += 1
        elif ch in "Tt":
            t += 1

    out = []
    while True:
        if g > 0:
            out.append("G")
        g -= 1
        if p > 0:
            out.append("P")
        p -= 1
        if l > 0:
            out.append("L")
        l -= 1
        if t > 0:
            out.append("T")
        t -= 1
        if not (g > 0 or p > 0 or l > 0 or t > 0):
            break
    sys.stdout.write("".join(out))


main()
