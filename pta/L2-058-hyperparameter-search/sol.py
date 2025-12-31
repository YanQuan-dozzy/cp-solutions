import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    c = [int(data[p + i]) for i in range(n)]
    p += n

    mx = max(c)
    out = [" ".join(str(i + 1) for i in range(n) if c[i] == mx)]

    ord_idx = sorted(range(n), key=lambda i: (c[i], i))
    sv = [c[i] for i in ord_idx]

    m = int(data[p]); p += 1
    for _ in range(m):
        x = int(data[p]); p += 1
        lo, hi = 0, n          # 第一个 sv > x
        while lo < hi:
            mid = (lo + hi) >> 1
            if sv[mid] <= x:
                lo = mid + 1
            else:
                hi = mid
        out.append(str(ord_idx[lo] + 1) if lo < n else "0")

    sys.stdout.write("\n".join(out) + "\n")


main()
