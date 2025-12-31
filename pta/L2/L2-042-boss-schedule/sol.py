import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    v = [("00:00:00", "00:00:00")]
    p = 1
    for _ in range(n):
        a = data[p].decode()
        b = data[p + 2].decode()
        p += 3
        v.append((a, b))
    v.append(("23:59:59", "23:59:59"))
    v.sort()

    out = []
    for i in range(len(v) - 1):
        if v[i][1] != v[i + 1][0]:
            out.append(v[i][1] + " - " + v[i + 1][0])
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
