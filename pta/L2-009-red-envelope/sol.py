import sys
from functools import cmp_to_key


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    money = [0] * (n + 1)
    cnt = [0] * (n + 1)

    for i in range(1, n + 1):
        k = int(data[pos]); pos += 1
        for _ in range(k):
            pid = int(data[pos]); v = int(data[pos + 1]); pos += 2
            money[pid] += v
            money[i] -= v
            cnt[pid] += 1

    order = list(range(1, n + 1))

    def cmp(a, b):
        if money[a] != money[b]:
            return -1 if money[a] > money[b] else 1
        if cnt[a] != cnt[b]:
            return -1 if cnt[a] > cnt[b] else 1
        return -1 if a < b else (1 if a > b else 0)

    order.sort(key=cmp_to_key(cmp))

    out = []
    for pid in order:
        v = money[pid]
        q = v // 100 if v >= 0 else -((-v) // 100)
        r = v - q * 100
        if r < 0:
            r = -r
        out.append("%d %d.%02d" % (pid, q, r))
    sys.stdout.write("\n".join(out) + "\n")


main()
