import sys
import math

MASK = 0xFFFFFFFF


class MT19937:
    __slots__ = ("mt", "idx")

    def __init__(self, seed):
        mt = [0] * 624
        mt[0] = seed & MASK
        for i in range(1, 624):
            mt[i] = (1812433253 * (mt[i - 1] ^ (mt[i - 1] >> 30)) + i) & MASK
        self.mt = mt
        self.idx = 624

    def _twist(self):
        mt = self.mt
        for i in range(624):
            y = (mt[i] & 0x80000000) | (mt[(i + 1) % 624] & 0x7FFFFFFF)
            v = mt[(i + 397) % 624] ^ (y >> 1)
            if y & 1:
                v ^= 0x9908B0DF
            mt[i] = v
        self.idx = 0

    def next(self):
        if self.idx >= 624:
            self._twist()
        y = self.mt[self.idx]
        self.idx += 1
        y ^= y >> 11
        y ^= (y << 7) & 0x9D2C5680
        y ^= (y << 15) & 0xEFC60000
        y ^= y >> 18
        return y & MASK

    def uniform(self, urange):
        """libstdc++ uniform_int_distribution{0, urange} 的 Lemire 下采样分支"""
        rng = urange + 1
        product = self.next() * rng
        low = product & MASK
        if low < rng:
            threshold = ((-rng) & MASK) % rng
            while low < threshold:
                product = self.next() * rng
                low = product & MASK
        return product >> 32

    def shuffle(self, v, n):
        """libstdc++ std::shuffle 快速分支（成对洗牌）"""
        if (n & 1) == 0:
            d = self.uniform(1)
            v[1], v[d] = v[d], v[1]
            i = 2
        else:
            i = 1
        while i != n:
            sr = i + 1
            x = self.uniform(sr * (sr + 1) - 1)
            first = x // (sr + 1)
            second = x % (sr + 1)
            v[i], v[first] = v[first], v[i]
            i += 1
            v[i], v[second] = v[second], v[i]
            i += 1


RNG = MT19937(1234567)
EPS = 1e-9


def better(m, s, bm, bs):
    if m + EPS < bm:
        return True
    if abs(m - bm) <= EPS and s + EPS < bs:
        return True
    return False


def route_len(st, r, D):
    s = 0.0
    cur = st
    for x in r:
        s += D[cur][x]
        cur = x
    return s


def two_opt(st, r, D):
    k = len(r)
    improved = True
    while improved:
        improved = False
        for i in range(k):
            if improved:
                break
            for j in range(i + 1, k):
                prow = D[st if i == 0 else r[i - 1]]
                olde = prow[r[i]]
                newe = prow[r[j]]
                if j + 1 < k:
                    olde += D[r[j]][r[j + 1]]
                    newe += D[r[i]][r[j + 1]]
                if newe + EPS < olde:
                    r[i:j + 1] = r[i:j + 1][::-1]
                    improved = True
                    break


def ins_cost(st, r, pos, x, D):
    prev = st if pos == 0 else r[pos - 1]
    if pos == len(r):
        return D[prev][x]
    nxt = r[pos]
    return D[prev][x] + D[x][nxt] - D[prev][nxt]


def len_after_remove(r, st, idx, cur_len, D):
    n = len(r)
    prev = st if idx == 0 else r[idx - 1]
    cur = r[idx]
    olde = D[prev][cur]
    newe = 0.0
    if idx + 1 < n:
        nxt = r[idx + 1]
        olde += D[cur][nxt]
        newe += D[prev][nxt]
    return cur_len - olde + newe


def len_after_insert(r, st, pos, x, cur_len, D):
    n = len(r)
    prev = st if pos == 0 else r[pos - 1]
    if pos == n:
        return cur_len + D[prev][x]
    nxt = r[pos]
    return cur_len - D[prev][nxt] + D[prev][x] + D[x][nxt]


def len_after_replace(r, st, pos, x, cur_len, D):
    n = len(r)
    prev = st if pos == 0 else r[pos - 1]
    oldp = r[pos]
    olde = D[prev][oldp]
    newe = D[prev][x]
    if pos + 1 < n:
        nxt = r[pos + 1]
        olde += D[oldp][nxt]
        newe += D[x][nxt]
    return cur_len - olde + newe


class Sol:
    __slots__ = ("o", "d", "lo", "ld")

    def __init__(self):
        self.o = []
        self.d = []
        self.lo = 0.0
        self.ld = 0.0

    def mk(self):
        return self.lo if self.lo > self.ld else self.ld

    def copy(self):
        s = Sol()
        s.o = self.o[:]
        s.d = self.d[:]
        s.lo = self.lo
        s.ld = self.ld
        return s


def build_init(D, so, sd):
    ordv = list(range(20))
    RNG.shuffle(ordv, 20)

    a = Sol()
    for x in ordv:
        bm = 1e100
        bs = 1e100
        who = -1
        pos = -1

        lo = a.lo
        ld = a.ld
        o = a.o
        for q in range(len(o) + 1):
            nlo = lo + ins_cost(so, o, q, x, D)
            nm = nlo if nlo > ld else ld
            ns = nlo + ld
            if better(nm, ns, bm, bs):
                bm = nm
                bs = ns
                who = 0
                pos = q
        d = a.d
        for q in range(len(d) + 1):
            nld = ld + ins_cost(sd, d, q, x, D)
            nm = lo if lo > nld else nld
            ns = lo + nld
            if better(nm, ns, bm, bs):
                bm = nm
                bs = ns
                who = 1
                pos = q

        if who == 0:
            a.o.insert(pos, x)
        else:
            a.d.insert(pos, x)
        a.lo = route_len(so, a.o, D)
        a.ld = route_len(sd, a.d, D)
    return a


def local_search(a, D, so, sd):
    two_opt(so, a.o, D)
    two_opt(sd, a.d, D)
    a.lo = route_len(so, a.o, D)
    a.ld = route_len(sd, a.d, D)

    it = 0
    while it < 400:
        it += 1
        bm = a.mk()
        bs = a.lo + a.ld
        typ = -1
        ai = ap = bj = -1

        o = a.o
        d = a.d
        lo = a.lo
        ld = a.ld
        no = len(o)
        nd = len(d)

        # O -> D 单点搬移
        for i in range(no):
            nlo = len_after_remove(o, so, i, lo, D)
            x = o[i]
            for q in range(nd + 1):
                nld = len_after_insert(d, sd, q, x, ld, D)
                nm = nlo if nlo > nld else nld
                ns = nlo + nld
                if better(nm, ns, bm, bs):
                    bm = nm
                    bs = ns
                    typ = 0
                    ai = i
                    ap = q
        # D -> O 单点搬移
        for j in range(nd):
            nld = len_after_remove(d, sd, j, ld, D)
            x = d[j]
            for q in range(no + 1):
                nlo = len_after_insert(o, so, q, x, lo, D)
                nm = nlo if nlo > nld else nld
                ns = nlo + nld
                if better(nm, ns, bm, bs):
                    bm = nm
                    bs = ns
                    typ = 1
                    ai = j
                    ap = q
        # 跨路线单点交换
        for i in range(no):
            xo = o[i]
            for j in range(nd):
                nlo = len_after_replace(o, so, i, d[j], lo, D)
                nld = len_after_replace(d, sd, j, xo, ld, D)
                nm = nlo if nlo > nld else nld
                ns = nlo + nld
                if better(nm, ns, bm, bs):
                    bm = nm
                    bs = ns
                    typ = 2
                    ai = i
                    bj = j

        # 2-opt*
        preO = [0.0] * (no + 1)
        sufO = [0.0] * (no + 1)
        preD = [0.0] * (nd + 1)
        sufD = [0.0] * (nd + 1)
        for i in range(no):
            prev = so if i == 0 else o[i - 1]
            preO[i + 1] = preO[i] + D[prev][o[i]]
        for i in range(no - 1, -1, -1):
            sufO[i] = sufO[i + 1] + (D[o[i]][o[i + 1]] if i + 1 < no else 0.0)
        for j in range(nd):
            prev = sd if j == 0 else d[j - 1]
            preD[j + 1] = preD[j] + D[prev][d[j]]
        for j in range(nd - 1, -1, -1):
            sufD[j] = sufD[j + 1] + (D[d[j]][d[j + 1]] if j + 1 < nd else 0.0)

        for i in range(no + 1):
            for j in range(nd + 1):
                if (i == no and j == nd) or (i == 0 and j == 0):
                    continue
                if j == nd:
                    nlo = preO[i]
                else:
                    last = so if i == 0 else o[i - 1]
                    nlo = preO[i] + D[last][d[j]] + sufD[j]
                if i == no:
                    nld = preD[j]
                else:
                    last = sd if j == 0 else d[j - 1]
                    nld = preD[j] + D[last][o[i]] + sufO[i]
                nm = nlo if nlo > nld else nld
                ns = nlo + nld
                if better(nm, ns, bm, bs):
                    bm = nm
                    bs = ns
                    typ = 3
                    ai = i
                    bj = j

        if typ == -1:
            break

        if typ == 0:
            x = o.pop(ai)
            d.insert(ap, x)
        elif typ == 1:
            x = d.pop(ai)
            o.insert(ap, x)
        elif typ == 2:
            o[ai], d[bj] = d[bj], o[ai]
        else:
            newo = o[:ai] + d[bj:]
            newd = d[:bj] + o[ai:]
            a.o = newo
            a.d = newd

        two_opt(so, a.o, D)
        two_opt(sd, a.d, D)
        a.lo = route_len(so, a.o, D)
        a.ld = route_len(sd, a.d, D)


def perturb(a):
    mode = RNG.next() % 3
    if mode == 0:
        r = a.o if (RNG.next() & 1) else a.d
        k = len(r)
        if k >= 4:
            i = RNG.next() % k
            j = RNG.next() % k
            if i > j:
                i, j = j, i
            if i < j:
                r[i:j + 1] = r[i:j + 1][::-1]
    elif mode == 1:
        if len(a.o) > 1:
            i = RNG.next() % len(a.o)
            x = a.o.pop(i)
            q = RNG.next() % (len(a.d) + 1)
            a.d.insert(q, x)
    else:
        if a.o and a.d:
            # C++ 实参求值顺序未指定；GCC 从右向左，故先取 d 的下标
            j = RNG.next() % len(a.d)
            i = RNG.next() % len(a.o)
            a.o[i], a.d[j] = a.d[j], a.o[i]


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    T = int(data[p]); p += 1
    out = []
    for _ in range(T):
        so = (7.0, 7.0)
        sd = (8.0, 8.0)
        ans = []
        for g in range(20):
            pts = []
            for i in range(20):
                pts.append((float(int(data[p])), float(int(data[p + 1]))))
                p += 2
            allp = pts + [so, sd]
            D = []
            for a in allp:
                row = []
                ax = a[0]
                ay = a[1]
                for b in allp:
                    dx = ax - b[0]
                    dy = ay - b[1]
                    row.append(math.sqrt(dx * dx + dy * dy))
                D.append(row)

            best = Sol()
            best.lo = best.ld = 1e100
            for _r in range(32):
                cur = build_init(D, 20, 21)
                local_search(cur, D, 20, 21)
                if better(cur.mk(), cur.lo + cur.ld, best.mk(), best.lo + best.ld):
                    best = cur
            for _t in range(32):
                cand = best.copy()
                perturb(cand)
                local_search(cand, D, 20, 21)
                if better(cand.mk(), cand.lo + cand.ld, best.mk(), best.lo + best.ld):
                    best = cand
            ans.append(best)
            if best.o:
                so = pts[best.o[-1]]
            if best.d:
                sd = pts[best.d[-1]]

        out.append("20")
        for g in range(20):
            out.append("%d %d" % (len(ans[g].o), len(ans[g].d)))
            out.append(" ".join(str(x) for x in ans[g].o))
            out.append(" ".join(str(x) for x in ans[g].d))
    sys.stdout.write("\n".join(out) + "\n")


main()
