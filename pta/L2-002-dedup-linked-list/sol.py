import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    num = int(next(it))
    n = int(next(it))

    val = [0] * 100000
    nxt = [0] * 100000
    for _ in range(n):
        t = int(next(it))
        val[t] = int(next(it))
        nxt[t] = int(next(it))

    chk = [False] * 100000
    keep = []
    drop = []

    while num != -1:
        key = abs(val[num])
        if not chk[key]:
            chk[key] = True
            keep.append(num)
        else:
            drop.append(num)
        num = nxt[num]

    out = []
    for lst in (keep, drop):
        for i, node in enumerate(lst):
            tail = lst[i + 1] if i + 1 < len(lst) else -1
            if tail == -1:
                out.append("%05d %d -1" % (node, val[node]))
            else:
                out.append("%05d %d %05d" % (node, val[node], tail))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
