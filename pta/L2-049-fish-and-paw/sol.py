import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    m = int(data[p]); p += 1

    owners = [None] * (m + 1)
    for i in range(1, n + 1):
        k = int(data[p]); p += 1
        for _ in range(k):
            x = int(data[p]); p += 1
            lst = owners[x]
            if lst is None:
                owners[x] = [i]
            else:
                lst.append(i)

    mark = [0] * (n + 1)
    stamp = 0
    q = int(data[p]); p += 1
    out = []
    for _ in range(q):
        a = int(data[p]); b = int(data[p + 1]); p += 2
        stamp += 1
        la = owners[a]
        if la:
            for person in la:
                mark[person] = stamp
        cnt = 0
        lb = owners[b]
        if lb:
            for person in lb:
                if mark[person] == stamp:
                    cnt += 1
        out.append(str(cnt))

    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
