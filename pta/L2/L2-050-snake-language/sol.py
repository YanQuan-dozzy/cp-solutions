import sys


def make_sig(s):
    return b"".join(w[:1] for w in s.split())


def main():
    raw = sys.stdin.buffer.read().split(b"\n")
    lines = [x[:-1] if x.endswith(b"\r") else x for x in raw]
    if not lines:
        return

    n = int(lines[0])
    dic = {}
    for i in range(1, 1 + n):
        s = lines[i] if i < len(lines) else b""
        dic.setdefault(make_sig(s), []).append(s)
    for v in dic.values():
        v.sort()

    p = 1 + n
    m = int(lines[p]) if p < len(lines) else 0
    p += 1

    out = []
    for i in range(m):
        q = lines[p + i] if p + i < len(lines) else b""
        key = make_sig(q)
        if key in dic:
            out.append(b"|".join(dic[key]))
        else:
            out.append(q)

    sys.stdout.buffer.write(b"\n".join(out) + (b"\n" if out else b""))


main()
