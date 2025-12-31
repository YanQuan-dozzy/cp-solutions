import sys
from math import isqrt


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    out = []
    for i in range(1, n + 1):
        m = int(data[i])
        if m == 1:
            out.append("No\n")
            continue
        limit = isqrt(m)
        j = 2
        while j <= limit:
            if m % j == 0:
                break
            j += 1
        out.append("Yes\n" if j > limit else "No\n")
    sys.stdout.write("".join(out))


main()
