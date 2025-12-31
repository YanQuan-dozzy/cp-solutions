import sys

sys.setrecursionlimit(1_000_000)
MOD = 998244353


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    par = [0] * (n + 1)
    for i in range(2, n + 1):
        par[i] = int(data[p]); p += 1
    c = [0] * (n + 1)
    for i in range(1, n + 1):
        c[i] = int(data[p]); p += 1

    ch = [[] for _ in range(n + 1)]
    for i in range(2, n + 1):
        ch[par[i]].append(i)

    sz = [1] * (n + 1)
    for i in range(n, 1, -1):
        sz[par[i]] += sz[i]

    # 同构子树形状编号
    shp = [-1] * (n + 1)
    shape_id = {}
    rep = []
    for i in range(n, 0, -1):
        key = tuple(sorted(shp[v] for v in ch[i]))
        g = shape_id.get(key)
        if g is None:
            g = len(rep)
            shape_id[key] = g
            rep.append(i)
        shp[i] = g
    K = len(rep)

    pwv = [[0] * (n + 1) for _ in range(n + 1)]
    for d in range(1, n + 1):
        base = c[d] % MOD
        row = pwv[d]
        row[0] = 1
        for s in range(1, n + 1):
            row[s] = row[s - 1] * base % MOD

    # 每个形状的聚合转移
    trans = []
    for g in range(K):
        r = rep[g]
        nodes = []
        stk = [r]
        while stk:
            u = stk.pop()
            nodes.append(u)
            stk.extend(ch[u])
        agg = {}
        for u in nodes:
            path = []
            x = u
            while True:
                path.append(x)
                if x == r:
                    break
                x = par[x]
            ps = set(path)
            H = []
            for pp in path:
                for v in ch[pp]:
                    if v not in ps:
                        H.append(shp[v])
            H.sort()
            key = (sz[u], tuple(H))
            agg[key] = agg.get(key, 0) + 1
        tl = []
        for (s, Ht), cnt in agg.items():
            hsum = 0
            for h in Ht:
                hsum += sz[rep[h]]
            tl.append((s, sz[r] - hsum, cnt, Ht))
        trans.append(tl)

    memo = {}

    def solve(st, tot):
        v = memo.get(st)
        if v is not None:
            return v
        L = len(st)
        lim = tot if tot < n else n
        if lim == 0:
            v = [1]
        else:
            g = [0] * (lim + 1)
            g[0] = 1
            i = 0
            while i < L:
                gid = st[i]
                j = i
                while j < L and st[j] == gid:
                    j += 1
                m = j - i
                left = st[:i] + st[i + 1:]
                la = len(left)
                for (s, pathLen, cnt, Ht) in trans[gid]:
                    lb = len(Ht)
                    a = 0
                    b = 0
                    merged = []
                    while a < la and b < lb:
                        if left[a] <= Ht[b]:
                            merged.append(left[a]); a += 1
                        else:
                            merged.append(Ht[b]); b += 1
                    if a < la:
                        merged.extend(left[a:])
                    if b < lb:
                        merged.extend(Ht[b:])
                    nm = tuple(merged)

                    v2 = solve(nm, tot - pathLen)
                    coef = m * cnt % MOD
                    upto = lim if lim < len(v2) else len(v2)
                    for d in range(1, upto + 1):
                        g[d] = (g[d] + coef * pwv[d][s] % MOD * v2[d - 1]) % MOD
                i = j
            v = g
        memo[st] = v
        return v

    v = []
    for e in ch[1]:
        v.append(shp[e])
    v.sort()
    S0 = tuple(v)
    tot0 = 0
    for x in v:
        tot0 += sz[rep[x]]

    gvec = solve(S0, tot0)
    ans = 0
    lim = (tot0 if tot0 < n else n) + 1
    for k in range(1, n + 1):
        d = k - 1
        if d < lim:
            ans = (ans + pwv[k][n] * gvec[d]) % MOD
    sys.stdout.write(str(ans % MOD) + "\n")


main()
