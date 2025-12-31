import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    out = []
    p = 1
    for _ in range(n):
        a = data[p].decode()
        b = data[p + 1].decode()
        p += 2
        sa = sum(int(ch) for ch in a)
        sb = sum(int(ch) for ch in b)
        va = int(a)
        vb = int(b)
        a_ok = sb != 0 and va % sb == 0
        b_ok = sa != 0 and vb % sa == 0
        if a_ok == b_ok:
            out.append("A" if va > vb else "B")
        else:
            out.append("A" if a_ok else "B")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
