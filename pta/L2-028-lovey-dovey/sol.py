import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    female = bytearray(n)
    photos = []
    for _ in range(m):
        k = int(data[pos]); pos += 1
        ids = []
        for _ in range(k):
            t = data[pos]; pos += 1
            neg = (t[0] == 45)  # b'-'
            v = int(t)
            if v < 0:
                v = -v
            female[v] = 1 if neg else 0
            ids.append(v)
        photos.append(ids)

    ta = data[pos]; pos += 1
    tb = data[pos]; pos += 1
    a = int(ta)
    if a < 0:
        a = -a
    b = int(tb)
    if b < 0:
        b = -b
    female[a] = 1 if ta[0] == 45 else 0
    female[b] = 1 if tb[0] == 45 else 0

    score_a = [0.0] * n
    score_b = [0.0] * n

    for ids in photos:
        k = len(ids)
        add = 1.0 / k
        has_a = a in ids
        has_b = b in ids
        fa = female[a]
        if has_a:
            for p in ids:
                if female[p] != fa:
                    score_a[p] += add
        if has_b:
            fb = female[b]
            for p in ids:
                if female[p] != fb:
                    score_b[p] += add

    eps = 1e-9
    max_a = -1.0
    max_b = -1.0
    fa = female[a]
    fb = female[b]
    for i in range(n):
        if female[i] != fa and score_a[i] > max_a:
            max_a = score_a[i]
        if female[i] != fb and score_b[i] > max_b:
            max_b = score_b[i]

    def sid(i):
        return ("-" if female[i] else "") + str(i)

    out = []
    mutual = abs(score_a[b] - max_a) <= eps and abs(score_b[a] - max_b) <= eps
    if mutual:
        out.append(sid(a) + " " + sid(b))
    else:
        for i in range(n):
            if female[i] != fa and abs(score_a[i] - max_a) <= eps:
                out.append(sid(a) + " " + sid(i))
        for i in range(n):
            if female[i] != fb and abs(score_b[i] - max_b) <= eps:
                out.append(sid(b) + " " + sid(i))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
