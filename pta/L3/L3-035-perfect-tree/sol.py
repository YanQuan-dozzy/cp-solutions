import sys

INF = 4 * 10 ** 18


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    N = int(data[p]); p += 1
    if N <= 0:
        return

    col = [0] * (N + 1)
    pcost = [0] * (N + 1)
    children = [None] * (N + 1)

    for i in range(1, N + 1):
        col[i] = int(data[p])
        pcost[i] = int(data[p + 1])
        k = int(data[p + 2])
        p += 3
        children[i] = list(map(int, data[p:p + k]))
        p += k

    # 前序（父亲必在儿子之前），倒序即合法后序
    order = []
    stk = [1]
    while stk:
        u = stk.pop()
        order.append(u)
        ch = children[u]
        for v in ch:
            stk.append(v)

    sz = [0] * (N + 1)
    dp0 = [0] * (N + 1)
    dp1 = [0] * (N + 1)

    for u in reversed(order):
        s = 1
        base = 0
        sum0 = 0
        dl = []
        for v in children[u]:
            s += sz[v]
            base += sz[v] >> 1
            sum0 += dp0[v]
            if sz[v] & 1:
                dl.append(dp1[v] - dp0[v])
        sz[u] = s

        need = (s >> 1) - base
        odd = len(dl)
        hi = need + 1
        if hi > odd:
            hi = odd

        if hi >= 0:
            dl.sort()
            pre = [0] * (hi + 1)
            acc = 0
            for i in range(hi):
                acc += dl[i]
                pre[i + 1] = acc
        else:
            pre = [0]

        def getpre(t):
            if t < 0 or t > odd or t > hi:
                return INF
            return pre[t]

        cu0 = pcost[u] if col[u] else 0
        cu1 = 0 if col[u] else pcost[u]

        a1 = getpre(need - 1) + cu1
        a2 = getpre(need) + cu0
        dp0[u] = sum0 + (a1 if a1 < a2 else a2)
        if s & 1:
            b1 = getpre(need) + cu1
            b2 = getpre(need + 1) + cu0
            dp1[u] = sum0 + (b1 if b1 < b2 else b2)
        else:
            dp1[u] = INF

    sys.stdout.write(str(min(dp0[1], dp1[1])) + "\n")


main()
