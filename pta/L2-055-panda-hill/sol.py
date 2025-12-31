import sys


def to_sec(tok):
    h, m, s = tok.split(b":")
    return int(h) * 3600 + int(m) * 60 + int(s)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    ev = []
    p = 1
    for _ in range(n):
        st = to_sec(data[p])
        en = to_sec(data[p + 1])
        p += 2
        ev.append((st, 1))
        ev.append((en + 1, -1))

    # 同一时刻 -1 排在 +1 之前
    ev.sort()

    cur = 0
    ans = 0
    for _, d in ev:
        cur += d
        if cur > ans:
            ans = cur
    sys.stdout.write("%d\n" % ans)


main()
