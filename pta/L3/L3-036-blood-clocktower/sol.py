import sys

MODV = 998244353
sys.setrecursionlimit(1_000_000)


def make_ctx(n, ls, rs):
    m = len(ls)
    hl = [-1] * (n + 2)
    hr = [-1] * (n + 2)
    nl = [-1] * m
    nr = [-1] * m
    for i in range(m):
        nl[i] = hl[ls[i]]
        hl[ls[i]] = i
        nr[i] = hr[rs[i]]
        hr[rs[i]] = i
    return hl, nl, hr, nr


def compute_rmin(n, ls, hr, nr):
    inf = n + 1
    rmin = [inf] * (n + 2)
    p = list(range(n + 2))
    for r in range(1, n + 1):
        j = hr[r]
        while j >= 0:
            cur = ls[j]
            while p[cur] != cur:
                p[cur] = p[p[cur]]
                cur = p[cur]
            while cur <= r:
                rmin[cur] = r
                q = cur + 1
                while p[q] != q:
                    p[q] = p[p[q]]
                    q = p[q]
                p[cur] = q
                cur = q
            j = nr[j]
    return rmin


def compute_lmax(n, ls, rs, hl, nl):
    lmax = [0] * (n + 2)
    p = list(range(n + 2))
    for l in range(n, 0, -1):
        j = hl[l]
        while j >= 0:
            r = rs[j]
            cur = l
            while p[cur] != cur:
                p[cur] = p[p[cur]]
                cur = p[cur]
            while cur <= r:
                lmax[cur] = l
                q = cur + 1
                while p[q] != q:
                    p[q] = p[p[q]]
                    q = p[q]
                p[cur] = q
                cur = q
            j = nl[j]
    return lmax


def compute_ylim(n, ls, rs, hl, nl, hr, nr, rmin):
    inf = n + 1

    # 1) pre[x]
    pre = [0] * (n + 2)
    p = list(range(n + 2))

    def find(x):
        while p[x] != x:
            p[x] = p[p[x]]
            x = p[x]
        return x

    for x in range(1, n + 1):
        j = hr[x - 1]
        while j >= 0:
            l = ls[j]
            cur = find(rs[j])
            while cur >= l:
                q = find(cur - 1)
                p[cur] = q
                cur = q
            j = nr[j]
        pre[x] = find(x - 1) if x >= 2 else 0

    # 2) cond_a（迭代线段树）+ cond_b（吉司机线段树）
    cond_a = [inf] * (n + 2)
    cond_b = [1] * (n + 2)

    sz = 1
    while sz < n:
        sz <<= 1
    tree = [1 << 30] * (sz << 1)

    bsz = 1
    while bsz < n:
        bsz <<= 1
    bmx = [inf] * (bsz << 1)
    bse = [-1] * (bsz << 1)

    def b_pull(u):
        l = u << 1
        r = l | 1
        lmx = bmx[l]
        rmx = bmx[r]
        bmx[u] = lmx if lmx > rmx else rmx
        if lmx > rmx:
            s = bse[l] if bse[l] > rmx else rmx
        elif rmx > lmx:
            s = bse[r] if bse[r] > lmx else lmx
        else:
            s = bse[l] if bse[l] > bse[r] else bse[r]
        bse[u] = s

    def b_chmin(u, l, r, ql, qr, v):
        m0 = bmx[u]
        if qr < l or r < ql or v >= m0:
            return
        if ql <= l and r <= qr and v > bse[u]:
            bmx[u] = v
            return
        lc = u << 1
        rc = lc | 1
        if bmx[lc] > m0:
            bmx[lc] = m0
        if bmx[rc] > m0:
            bmx[rc] = m0
        m = (l + r) >> 1
        b_chmin(lc, l, m, ql, qr, v)
        b_chmin(rc, m + 1, r, ql, qr, v)
        b_pull(u)

    def b_qmax(u, l, r, ql, qr):
        if qr < l or r < ql:
            return -1
        m0 = bmx[u]
        if ql <= l and r <= qr:
            return m0
        lc = u << 1
        rc = lc | 1
        if bmx[lc] > m0:
            bmx[lc] = m0
        if bmx[rc] > m0:
            bmx[rc] = m0
        m = (l + r) >> 1
        a = b_qmax(lc, l, m, ql, qr)
        b = b_qmax(rc, m + 1, r, ql, qr)
        return a if a > b else b

    for x in range(n, 0, -1):
        j = hr[x]
        while j >= 0:
            i = sz + ls[j] - 1
            v = rs[j]
            if v < tree[i]:
                tree[i] = v
                i >>= 1
                while i > 0:
                    a = tree[i << 1]
                    b = tree[i << 1 | 1]
                    nv = a if a < b else b
                    if tree[i] == nv:
                        break
                    tree[i] = nv
                    i >>= 1
            j = nr[j]

        if x + 1 <= n:
            j = hl[x + 1]
            while j >= 0:
                b_chmin(1, 1, bsz, ls[j], rs[j], rs[j])
                j = nl[j]

        if rmin[x] == inf:
            continue

        pp = pre[x]
        if pp < x:
            lo = pp + sz
            hi = x + sz
            res = 1 << 30
            while lo < hi:
                if lo & 1:
                    if tree[lo] < res:
                        res = tree[lo]
                    lo += 1
                if hi & 1:
                    hi -= 1
                    if tree[hi] < res:
                        res = tree[hi]
                lo >>= 1
                hi >>= 1
            if res != (1 << 30):
                cond_a[x] = res + 1

        if rmin[x] == x:
            cond_b[x] = 1
        else:
            v = b_qmax(1, 1, bsz, x + 1, rmin[x])
            cond_b[x] = inf if v >= inf else v + 1

    ylim = [inf] * (n + 2)
    for x in range(1, n + 1):
        if rmin[x] == inf:
            continue
        v = x + 1
        if cond_a[x] > v:
            v = cond_a[x]
        if cond_b[x] > v:
            v = cond_b[x]
        ylim[x] = inf if v > n else v
    return ylim


def bit_kth(t, n, k):
    step = 1
    while (step << 1) <= n:
        step <<= 1
    idx = 0
    while step:
        if idx + step <= n and t[idx + step] < k:
            idx += step
            k -= t[idx]
        step >>= 1
    return idx + 1


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    ptr = 0
    t = int(data[ptr]); ptr += 1
    out = []

    for _ in range(t):
        n = int(data[ptr]); m = int(data[ptr + 1]); ptr += 2
        ls = [0] * m
        rs = [0] * m
        for i in range(m):
            ls[i] = int(data[ptr])
            rs[i] = int(data[ptr + 1])
            ptr += 2

        hl, nl, hr, nr = make_ctx(n, ls, rs)
        rmin = compute_rmin(n, ls, hr, nr)
        lmax = compute_lmax(n, ls, rs, hl, nl)
        ylim = compute_ylim(n, ls, rs, hl, nl, hr, nr, rmin)

        # 镜像求 xlim
        ls2 = [n + 1 - rs[i] for i in range(m)]
        rs2 = [n + 1 - ls[i] for i in range(m)]
        hl2, nl2, hr2, nr2 = make_ctx(n, ls2, rs2)
        rmin2 = [n + 1] * (n + 2)
        for y in range(1, n + 1):
            if lmax[y] > 0:
                rmin2[n + 1 - y] = n + 1 - lmax[y]
        ylim2 = compute_ylim(n, ls2, rs2, hl2, nl2, hr2, nr2, rmin2)
        xlim = [0] * (n + 2)
        for y in range(1, n + 1):
            v = ylim2[n + 1 - y]
            xlim[y] = 0 if v > n else n + 1 - v

        # Case 1
        diff = [0] * (n + 2)
        add_head = [-1] * (n + 2)
        add_nxt = [-1] * (n + 1)
        rem_head = [-1] * (n + 2)
        rem_nxt = [-1] * (n + 1)
        for pp in range(1, n + 1):
            lo = lmax[pp] if lmax[pp] > 1 else 1
            hi = rmin[pp] if rmin[pp] < n else n
            if lo <= hi:
                diff[lo] += 1
                diff[hi + 1] -= 1
                add_nxt[pp] = add_head[lo]
                add_head[lo] = pp
                rem_nxt[pp] = rem_head[hi + 1]
                rem_head[hi + 1] = pp

        bit = [0] * (n + 2)
        c1 = set()
        cur = 0
        for i in range(1, n + 1):
            cur += diff[i]
            pp = rem_head[i]
            while pp >= 0:
                k = pp
                while k <= n:
                    bit[k] -= 1
                    k += k & -k
                pp = rem_nxt[pp]
            pp = add_head[i]
            while pp >= 0:
                k = pp
                while k <= n:
                    bit[k] += 1
                    k += k & -k
                pp = add_nxt[pp]
            if cur == 2:
                a = bit_kth(bit, n, 1)
                b = bit_kth(bit, n, 2)
                if a > b:
                    a, b = b, a
                c1.add((a, b))

        # Case 2：二维数点
        cnt = [0] * (n + 2)
        for x in range(1, n + 1):
            if ylim[x] <= n:
                cnt[ylim[x]] += 1
        pos = [0] * (n + 2)
        acc = 0
        for v in range(1, n + 1):
            pos[v] = acc
            acc += cnt[v]
        order = [0] * acc
        fill = pos[:]
        for x in range(1, n + 1):
            if ylim[x] <= n:
                order[fill[ylim[x]]] = x
                fill[ylim[x]] += 1

        bit2 = [0] * (n + 2)
        ans = 0
        for y in range(1, n + 1):
            for k in range(pos[y], pos[y] + cnt[y]):
                i = order[k]
                while i <= n:
                    bit2[i] += 1
                    i += i & -i
            ub = xlim[y] if xlim[y] < y - 1 else y - 1
            i = ub
            while i > 0:
                ans += bit2[i]
                i &= i - 1

        for a, b in c1:
            if not (b >= ylim[a] and a <= xlim[b]):
                ans += 1

        out.append(str(ans % MODV))

    sys.stdout.write("\n".join(out) + "\n")


main()
