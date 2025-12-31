import sys

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    cnt = {}
    p = 0
    n = int(data[p]); p += 1
    for _ in range(n):
        k = int(data[p]); p += 1
        for _ in range(k):
            x = int(data[p]); p += 1
            cnt[x] = cnt.get(x, 0) + 1
    best_n = -1
    best_v = 0
    for v, c in cnt.items():
        if c > best_n or (c == best_n and v > best_v):
            best_n = c
            best_v = v
    sys.stdout.write("%d %d" % (best_v, best_n))

main()
