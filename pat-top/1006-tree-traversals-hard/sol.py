import sys
from collections import deque

sys.setrecursionlimit(100000)

C_IN, C_PRE, C_POST = 0, 1, 2


def main():
    data = sys.stdin.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    seqs = []
    for _ in range(3):
        row = []
        for _ in range(n):
            t = data[idx]; idx += 1
            row.append(0 if t == "-" else int(t))
        seqs.append(row)
    In, Pre, Post = seqs

    # pre[v][i] = 前 i 个位置中值 v 的出现次数
    pIn = [[0] * (n + 1) for _ in range(n + 1)]
    pPre = [[0] * (n + 1) for _ in range(n + 1)]
    pPost = [[0] * (n + 1) for _ in range(n + 1)]
    for v in range(1, n + 1):
        for i in range(n):
            pIn[v][i + 1] = pIn[v][i] + (In[i] == v)
            pPre[v][i + 1] = pPre[v][i] + (Pre[i] == v)
            pPost[v][i + 1] = pPost[v][i] + (Post[i] == v)

    def cIn(v, l, r):   # [l, r] 闭区间
        return 0 if l > r else pIn[v][r + 1] - pIn[v][l]

    def cPre(v, l, r):
        return 0 if l > r else pPre[v][r + 1] - pPre[v][l]

    def cPost(v, l, r):
        return 0 if l > r else pPost[v][r + 1] - pPost[v][l]

    def split_ok(i1, i2, p, p1, p2, q1, q2, v):
        k = p - i1
        for x in range(1, n + 1):
            L = cIn(x, i1, p - 1) + cPre(x, p1 + 1, p1 + k) + cPost(x, q1, q1 + k - 1)
            R = cIn(x, p + 1, i2) + cPre(x, p1 + k + 1, p2) + cPost(x, q1 + k, q2 - 1)
            if L and R:
                return False
            if v and x == v and (L or R):
                return False
        return True

    IMPOSSIBLE, AMBIGUOUS = -3, -2

    def rec(i1, i2, p1, p2, q1, q2):
        if i2 - i1 + 1 == 0:
            return 0
        if Pre[p1] and Post[q2] and Pre[p1] != Post[q2]:
            return IMPOSSIBLE
        found = -1
        for p in range(i1, i2 + 1):
            v = In[p]
            if not v:
                v = Pre[p1] if Pre[p1] else Post[q2]
            if Pre[p1] and Pre[p1] != v:
                continue
            if Post[q2] and Post[q2] != v:
                continue
            if not split_ok(i1, i2, p, p1, p2, q1, q2, v):
                continue
            k = p - i1
            mL = rec(i1, p - 1, p1 + 1, p1 + k, q1, q1 + k - 1)
            if mL == IMPOSSIBLE:
                continue
            mR = rec(p + 1, i2, p1 + k + 1, p2, q1 + k, q2 - 1)
            if mR == IMPOSSIBLE:
                continue
            if mL == AMBIGUOUS or mR == AMBIGUOUS:
                return AMBIGUOUS
            if found >= 0:
                return AMBIGUOUS
            found = mL + mR + (0 if v else 1)
        return IMPOSSIBLE if found < 0 else found

    lc, rc, val = [], [], []

    def build(i1, i2, p1, p2, q1, q2):
        if i2 - i1 + 1 == 0:
            return -1
        for p in range(i1, i2 + 1):
            v = In[p]
            if not v:
                v = Pre[p1] if Pre[p1] else Post[q2]
            if Pre[p1] and Pre[p1] != v:
                continue
            if Post[q2] and Post[q2] != v:
                continue
            if not split_ok(i1, i2, p, p1, p2, q1, q2, v):
                continue
            k = p - i1
            me = len(val)
            lc.append(-1); rc.append(-1); val.append(v)
            id_l = build(i1, p - 1, p1 + 1, p1 + k, q1, q1 + k - 1)
            ok_l = (p - 1 < i1) or id_l != -1
            id_r = -1
            ok_r = True
            if ok_l:
                id_r = build(p + 1, i2, p1 + k + 1, p2, q1 + k, q2 - 1)
                ok_r = (p + 1 > i2) or id_r != -1
            if ok_l and ok_r:
                lc[me] = id_l
                rc[me] = id_r
                return me
            del lc[me:], rc[me:], val[me:]
        return -1

    r = rec(0, n - 1, 0, n - 1, 0, n - 1)
    if r != 0 and r != 1:
        sys.stdout.write("Impossible\n")
        return

    root = build(0, n - 1, 0, n - 1, 0, n - 1)
    if root < 0:
        sys.stdout.write("Impossible\n")
        return

    used_v = [False] * (n + 1)
    for x in val:
        if x:
            used_v[x] = True
    last = 0
    for v in range(1, n + 1):
        if not used_v[v]:
            last = v
    for i in range(len(val)):
        if not val[i]:
            val[i] = last

    a1, a2, a3 = [], [], []

    def f1(u):
        if u < 0:
            return
        f1(lc[u]); a1.append(val[u]); f1(rc[u])

    def f2(u):
        if u < 0:
            return
        a2.append(val[u]); f2(lc[u]); f2(rc[u])

    def f3(u):
        if u < 0:
            return
        f3(lc[u]); f3(rc[u]); a3.append(val[u])

    f1(root); f2(root); f3(root)

    lv = []
    q = deque([root])
    while q:
        u = q.popleft()
        lv.append(val[u])
        if lc[u] >= 0:
            q.append(lc[u])
        if rc[u] >= 0:
            q.append(rc[u])

    out = []
    for arr in (a1, a2, a3, lv):
        out.append(" ".join(map(str, arr)))
    sys.stdout.write("\n".join(out) + "\n")


main()
