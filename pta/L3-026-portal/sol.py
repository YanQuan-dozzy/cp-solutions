import sys
import bisect

sys.setrecursionlimit(1000000)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); q = int(data[p + 1]); p += 2

    oc = []
    oa = [0] * q
    ob = [0] * q
    oy = [0] * q
    for i in range(q):
        oc.append(data[p]); p += 1
        oa[i] = int(data[p]); ob[i] = int(data[p + 1]); oy[i] = int(data[p + 2]); p += 3

    MAXS = n + 4 * q + 10
    lc = [0] * MAXS
    rc = [0] * MAXS
    par = [0] * MAXS
    sz = [0] * MAXS
    Wt = [0] * MAXS
    pri = [0] * MAXS
    isum = [0] * MAXS
    LP = [0] * MAXS
    RP = [0] * MAXS
    rv = bytearray(MAXS)
    cl = bytearray(MAXS)

    st_rstate = 2463534242

    def rnd():
        nonlocal st_rstate
        x = st_rstate
        x ^= (x << 13) & 0xFFFFFFFF
        x ^= x >> 17
        x ^= (x << 5) & 0xFFFFFFFF
        st_rstate = x
        return x

    def pull(x):
        l = lc[x]
        r = rc[x]
        sz[x] = sz[l] + sz[r] + 1
        a = RP[l]
        c = LP[r]
        wx = Wt[x]
        LP[x] = LP[l] if LP[l] else (wx if wx else LP[r])
        RP[x] = RP[r] if RP[r] else (wx if wx else RP[l])
        isum[x] = isum[l] + isum[r] + ((a * wx + wx * c) if wx else (a * c))

    def apply_rev(x):
        if not x:
            return
        lc[x], rc[x] = rc[x], lc[x]
        LP[x], RP[x] = RP[x], LP[x]
        rv[x] ^= 1

    def push(x):
        if rv[x]:
            apply_rev(lc[x])
            apply_rev(rc[x])
            rv[x] = 0

    def root_of(x):
        while par[x]:
            x = par[x]
        return x

    def get_rank(x):
        stk = []
        y = x
        while y:
            stk.append(y)
            y = par[y]
        for i in range(len(stk) - 1, -1, -1):
            push(stk[i])
        r = sz[lc[x]]
        while par[x]:
            px = par[x]
            if rc[px] == x:
                r += sz[lc[px]] + 1
            x = px
        return r

    def split(x, k):
        if not x:
            return 0, 0
        push(x)
        if sz[lc[x]] >= k:
            A, B = split(lc[x], k)
            lc[x] = B
            if B:
                par[B] = x
            pull(x)
            par[x] = 0
            return A, x
        else:
            A, B = split(rc[x], k - sz[lc[x]] - 1)
            rc[x] = A
            if A:
                par[A] = x
            pull(x)
            par[x] = 0
            return x, B

    def merge_(a, b):
        if not a:
            if b:
                par[b] = 0
            return b
        if not b:
            if a:
                par[a] = 0
            return a
        if pri[a] < pri[b]:
            push(a)
            t = merge_(rc[a], b)
            rc[a] = t
            if t:
                par[t] = a
            pull(a)
            par[a] = 0
            return a
        else:
            push(b)
            t = merge_(a, lc[b])
            lc[b] = t
            if t:
                par[t] = b
            pull(b)
            par[b] = 0
            return b

    ans = [0]

    def C(r):
        return isum[r] + (LP[r] * RP[r] if cl[r] else 0) if r else 0

    def open_it(r):
        if r and cl[r]:
            ans[0] -= C(r)
            cl[r] = 0
            ans[0] += C(r)

    def close_it(r):
        if r and not cl[r]:
            ans[0] -= C(r)
            cl[r] = 1
            ans[0] += C(r)

    def split_top(r, k):
        ans[0] -= C(r)
        cl[r] = 0
        a, b = split(r, k)
        if a:
            cl[a] = 0
        if b:
            cl[b] = 0
        ans[0] += C(a) + C(b)
        return a, b

    def merge_top(a, b):
        ans[0] -= C(a) + C(b)
        r = merge_(a, b)
        if r:
            cl[r] = 0
        ans[0] += C(r)
        return r

    def cut_edge(u, v):
        ru = root_of(u)
        a1 = get_rank(u)
        b1 = get_rank(v)
        if cl[ru]:
            s = sz[ru]
            if (a1 == s - 1 and b1 == 0) or (b1 == s - 1 and a1 == 0):
                open_it(ru)
                return
            k = min(a1, b1) + 1
            A, B = split_top(ru, k)
            merge_top(B, A)
        else:
            k = min(a1, b1) + 1
            split_top(ru, k)

    def join_paths(x, y, mid):
        rx = root_of(x)
        if get_rank(x) != sz[rx] - 1:
            apply_rev(rx)
        ry = root_of(y)
        if get_rank(y) != 0:
            apply_rev(ry)
        rx = root_of(x)
        ry = root_of(y)
        if rx == ry:
            nr = merge_top(mid, rx)
            close_it(nr)
        else:
            t = merge_top(rx, mid)
            merge_top(t, ry)

    # ---- 键压缩 + 树状数组 ----
    keys = sorted({(oa[i] << 32) | oy[i] for i in range(q)} | {(ob[i] << 32) | oy[i] for i in range(q)})
    K = len(keys)
    bit = [0] * (K + 1)

    def bit_add(i, v):
        i += 1
        while i <= K:
            bit[i] += v
            i += i & (-i)

    def bit_sum(i):
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & (-i)
        return s

    # 二分找第 k 个活跃元素（1 基），返回 0 基下标
    step0 = 1
    while (step0 << 1) <= K:
        step0 <<= 1

    def bit_kth(k):
        pos = 0
        step = step0
        while step:
            if pos + step <= K and bit[pos + step] < k:
                pos += step
                k -= bit[pos]
            step >>= 1
        return pos

    keyidx = [0] * (2 * q)
    for i in range(q):
        keyidx[2 * i] = bisect.bisect_left(keys, (oa[i] << 32) | oy[i])
        keyidx[2 * i + 1] = bisect.bisect_left(keys, (ob[i] << 32) | oy[i])

    epB = [0] * K
    epA = [0] * K
    total = [0]

    def get_lu(x, idx):
        cnt = bit_sum(idx)
        U = x
        L = x
        if cnt + 1 <= total[0]:
            j = bit_kth(cnt + 1)
            if (keys[j] >> 32) == x:
                U = epB[j]
        if cnt >= 1:
            j = bit_kth(cnt)
            if (keys[j] >> 32) == x:
                L = epA[j]
        return L, U

    trips = sorted({(oa[i], ob[i], oy[i]) for i in range(q)})
    ids = {}

    NN = 0
    for x in range(1, n + 1):
        NN += 1
        sz[NN] = 1
        Wt[NN] = x
        LP[NN] = RP[NN] = x
        cl[NN] = 1
        pri[NN] = rnd()
    a0 = 0
    for x in range(1, n + 1):
        a0 += x * x
    ans[0] = a0

    out = []
    for i in range(q):
        a = oa[i]
        b = ob[i]
        y = oy[i]
        ka = keyidx[2 * i]
        kb = keyidx[2 * i + 1]

        if oc[i] == b'+':
            newids = []
            for _ in range(4):
                NN += 1
                sz[NN] = 1
                pri[NN] = rnd()
                newids.append(NN)
            ids[(a, b, y)] = newids
            Ba, Aa, Bb, Ab = newids

            La, Ua = get_lu(a, ka)
            Lb, Ub = get_lu(b, kb)

            if La == Ua:
                open_it(root_of(La))
            else:
                cut_edge(La, Ua)
            if Lb == Ub:
                open_it(root_of(Lb))
            else:
                cut_edge(Lb, Ub)

            bit_add(ka, 1); epB[ka] = Ba; epA[ka] = Aa
            bit_add(kb, 1); epB[kb] = Bb; epA[kb] = Ab
            total[0] += 2

            m1 = merge_(Ba, Ab)
            m2 = merge_(Bb, Aa)
            join_paths(La, Ub, m1)
            join_paths(Lb, Ua, m2)
        else:
            Ba, Aa, Bb, Ab = ids[(a, b, y)]

            bit_add(ka, -1)
            bit_add(kb, -1)
            total[0] -= 2

            La, Ua = get_lu(a, ka)
            Lb, Ub = get_lu(b, kb)

            cut_edge(La, Ba)
            cut_edge(Ab, Ub)
            cut_edge(Lb, Bb)
            cut_edge(Aa, Ua)

            join_paths(La, Ua, 0)
            join_paths(Lb, Ub, 0)

        out.append(str(ans[0]))

    sys.stdout.write("\n".join(out) + "\n")


main()
