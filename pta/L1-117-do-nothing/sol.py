import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    st = {}
    p = 1
    for _ in range(n):
        if p + 1 >= len(data):
            break
        id_ = int(data[p]); v = int(data[p + 1]); p += 2
        if v == 1:
            st[id_] = 1
        elif id_ not in st:
            st[id_] = 0

    out = [str(i) for i in sorted(st) if st[i] == 0]
    sys.stdout.write((" ".join(out) if out else "NONE") + "\n")


main()
