import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    m = int(data[p]); p += 1
    used = set()
    for _ in range(m):
        n = int(data[p]); p += 1
        group = data[p:p + n]
        p += n
        if n != 1:
            used.update(group)

    q = int(data[p]); p += 1
    out = []
    for _ in range(q):
        sid = data[p]; p += 1
        if sid not in used:
            out.append(sid.decode())
            used.add(sid)

    if out:
        sys.stdout.write(" ".join(out))
    else:
        sys.stdout.write("No one is handsome")


main()
