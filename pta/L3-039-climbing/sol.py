import sys
import math
import heapq
import struct
from array import array

KNN = 8
INF = 1e18


def f32(x):
    return struct.unpack('f', struct.pack('f', x))[0]


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    T = int(data[p]); p += 1
    out = []

    for _ in range(T):
        n = int(data[p]); p += 1
        PX = [0] * n
        PY = [0] * n
        for i in range(n):
            PX[i] = int(data[p])
            PY[i] = int(data[p + 1])
            p += 2

        # d / b 用 array('f') 存储，赋值自动按 32 位浮点舍入（与 C 的 float 一致）
        d = [array('f', bytes(4 * n)) for _ in range(n)]
        b = [array('f', [3e38]) * n for _ in range(n)]

        for i in range(n):
            xi = PX[i]
            yi = PY[i]
            di = d[i]
            for j in range(i + 1, n):
                dx = xi - PX[j]
                dy = yi - PY[j]
                val = float(dx * dx + dy * dy)
                di[j] = val
                d[j][i] = val

        # ---------- 候选：K 近邻 + 八方向最近 + MST ----------
        inCand = [bytearray(n) for _ in range(n)]
        cand = [[] for _ in range(n)]

        def addcand(u, v):
            if u == v or u >= n or v >= n:
                return
            if u == n - 1 or v == n - 1:
                return
            if inCand[u][v]:
                return
            inCand[u][v] = 1
            inCand[v][u] = 1
            if len(cand[u]) < 40:
                cand[u].append(v)
            if len(cand[v]) < 40:
                cand[v].append(u)

        for u in range(n):
            best = [-1] * KNN
            bd = [3e38] * KNN
            octp = [-1] * 8
            od = [3e38] * 8
            du = d[u]
            xu = PX[u]
            yu = PY[u]
            for v in range(n):
                if v == u:
                    continue
                dd = du[v]
                if dd < bd[KNN - 1]:
                    for i in range(KNN):
                        if dd < bd[i]:
                            for j in range(KNN - 1, i, -1):
                                bd[j] = bd[j - 1]
                                best[j] = best[j - 1]
                            bd[i] = dd
                            best[i] = v
                            break
                dx = PX[v] - xu
                dy = PY[v] - yu
                if dx >= 0:
                    s = (0 if dx >= dy else 1) if dy >= 0 else (3 if -dy >= dx else 2)
                else:
                    s = (4 if -dx >= dy else 5) if dy >= 0 else (7 if dy >= dx else 6)
                if dd < od[s]:
                    od[s] = dd
                    octp[s] = v
            for i in range(KNN):
                if best[i] >= 0:
                    addcand(u, best[i])
            for i in range(8):
                if octp[i] >= 0:
                    addcand(u, octp[i])

        # MST(Prim)
        low = [INF] * n
        frm = [-1] * n
        done = bytearray(n)
        mst = [[] for _ in range(n)]
        low[0] = 0.0
        for _ in range(n):
            u = -1
            bv = INF
            for v in range(n):
                if not done[v] and low[v] < bv:
                    bv = low[v]
                    u = v
            if u < 0:
                break
            done[u] = 1
            if frm[u] >= 0:
                addcand(u, frm[u])
                mst[u].append(frm[u])
                mst[frm[u]].append(u)
            row = d[u]
            for v in range(n):
                if not done[v] and row[v] < low[v]:
                    low[v] = row[v]
                    frm[v] = u

        g2 = [0.0] * n
        vis = bytearray(n)
        vis[n - 1] = 1
        stk = [n - 1]
        while stk:
            u = stk.pop()
            gu = g2[u]
            for v in mst[u]:
                if not vis[v]:
                    vis[v] = 1
                    w = d[u][v]
                    g2[v] = gu if gu > w else w
                    stk.append(v)

        def mec2(u, v, k, duv):
            duk = d[u][k]
            dvk = d[v][k]
            if duv >= duk:
                if duv >= dvk:
                    mx, md, mn = duv, duk, dvk
                else:
                    mx, md, mn = dvk, duv, duk
            else:
                if duk >= dvk:
                    mx, md, mn = duk, duv, dvk
                else:
                    mx, md, mn = dvk, duv, duk
            if md + mn <= mx:
                return mx * 0.25
            t = md + mn - mx
            return mx * md * mn / (4.0 * md * mn - t * t)

        # ---------- min-max Dijkstra ----------
        goal = n - 1
        ans = INF
        heap = []
        stamp = [0] * n
        stamp_cur = 0

        def relax(u, v, val):
            f = f32(val)
            if f < b[u][v]:
                b[u][v] = f
                b[v][u] = f
                id_ = u * n + v if u < v else v * n + u
                heapq.heappush(heap, (f, id_))

        relax(0, 1, float(d[0][1]) * 0.25)

        while heap:
            fval, id_ = heapq.heappop(heap)
            u, v = divmod(id_, n)
            r2 = b[u][v]
            if fval != r2:
                continue
            if r2 >= ans:
                break

            fin = mec2(u, v, goal, float(b[u][v]))
            if fin < r2:
                fin = r2
            if fin < ans:
                ans = fin

            lim4 = 4.0 * ans
            if g2[u] >= lim4 or g2[v] >= lim4:
                continue

            duv = float(d[u][v])
            bu_row = b[u]
            bv_row = b[v]
            stamp_cur += 1
            for side in range(2):
                w = v if side else u
                rr = b[w]
                for k in cand[w]:
                    if k == u or k == v:
                        continue
                    if stamp[k] == stamp_cur:
                        continue
                    stamp[k] = stamp_cur
                    if g2[k] >= lim4:
                        continue
                    bu = bu_row[k]
                    bv = bv_row[k]
                    if bu <= fval and bv <= fval:
                        continue
                    duk = float(d[u][k])
                    dvk = float(d[v][k])
                    lim = bu if bu > bv else bv
                    mx = duv if duv > duk else duk
                    if dvk > mx:
                        mx = dvk
                    if mx * 0.25 >= lim:
                        continue
                    if duv + duk + dvk - mx <= mx:
                        cost = mx * 0.25
                    else:
                        s2 = duv + duk + dvk
                        mn = duv if duv < duk else duk
                        if dvk < mn:
                            mn = dvk
                        md = s2 - mx - mn
                        num = mx * md * mn
                        t2 = md + mn - mx
                        den = 4.0 * md * mn - t2 * t2
                        if num >= lim * den:
                            continue
                        cost = num / den
                    if cost < r2:
                        cost = r2
                    cf = f32(cost)
                    if cf < bu:
                        relax(u, k, cost)
                    if cf < bv:
                        relax(v, k, cost)

        out.append("%.10f" % math.sqrt(ans))

    sys.stdout.write("\n".join(out) + "\n")


main()
