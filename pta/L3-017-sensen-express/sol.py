import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    q = int(data[p]); p += 1
    m = n - 1
    a = [int(x) for x in data[p:p + m]]
    p += m

    segs = []
    for _ in range(q):
        s = int(data[p]); t = int(data[p + 1]); p += 2
        if s > t:
            s, t = t, s
        segs.append((t, s))
    segs.sort()

    size = 1
    log = 0
    while size < m:
        size <<= 1
        log += 1
    INF = 10 ** 30
    d = [INF] * (2 * size)
    for i in range(m):
        d[size + i] = a[i]
    for i in range(size - 1, 0, -1):
        x = d[2 * i]; y = d[2 * i + 1]
        d[i] = x if x < y else y
    lz = [0] * size

    def all_apply(k, f):
        d[k] += f
        if k < size:
            lz[k] += f

    ans = 0
    for t, s in segs:
        l = s + size
        r = t + size            # 区间 [s, t) 对应边 s..t-1
        # push 到边界
        for i in range(log, 0, -1):
            if ((l >> i) << i) != l:
                k = l >> i
                f = lz[k]
                if f:
                    all_apply(2 * k, f)
                    all_apply(2 * k + 1, f)
                    lz[k] = 0
            if ((r >> i) << i) != r:
                k = (r - 1) >> i
                f = lz[k]
                if f:
                    all_apply(2 * k, f)
                    all_apply(2 * k + 1, f)
                    lz[k] = 0

        # 区间最小值
        l0, r0 = l, r
        res = INF
        while l0 < r0:
            if l0 & 1:
                if d[l0] < res:
                    res = d[l0]
                l0 += 1
            if r0 & 1:
                r0 -= 1
                if d[r0] < res:
                    res = d[r0]
            l0 >>= 1
            r0 >>= 1

        if res <= 0:
            continue
        ans += res

        # 区间减 res
        l0, r0 = l, r
        while l0 < r0:
            if l0 & 1:
                all_apply(l0, -res)
                l0 += 1
            if r0 & 1:
                r0 -= 1
                all_apply(r0, -res)
            l0 >>= 1
            r0 >>= 1

        # 回溯更新
        for i in range(1, log + 1):
            if ((l >> i) << i) != l:
                k = l >> i
                x = d[2 * k]; y = d[2 * k + 1]
                d[k] = x if x < y else y
            if ((r >> i) << i) != r:
                k = (r - 1) >> i
                x = d[2 * k]; y = d[2 * k + 1]
                d[k] = x if x < y else y

    sys.stdout.write(str(ans) + "\n")


main()
