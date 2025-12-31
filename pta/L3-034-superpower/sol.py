import sys
from bisect import bisect_right

INF = 1 << 29          # 不可达
SH = 9                 # key = 时间 * 512 + 边数


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    N = int(data[p]); M = int(data[p + 1]); Me = int(data[p + 2]); D = int(data[p + 3])
    p += 4

    city = []
    ab = []
    alive = []
    citygroups = [[] for _ in range(M)]
    byability = {}

    curcity = 0
    E = 0
    for i in range(N):
        c = int(data[p]); a = int(data[p + 1]); p += 2
        if i == 0:
            curcity = c
            E = a
        else:
            gid = len(ab)
            city.append(c)
            ab.append(a)
            alive.append(True)
            citygroups[c].append(gid)
            byability.setdefault(a, []).append(gid)

    # ---------- 全源最短路：(时间, 边数) 打包成一个整数 ----------
    key = [[INF] * M for _ in range(M)]
    for i in range(M):
        key[i][i] = 0
    for _ in range(Me):
        u = int(data[p]); v = int(data[p + 1]); w = int(data[p + 2]); p += 3
        k = (w << SH) + 1
        if k < key[u][v]:
            key[u][v] = k
            key[v][u] = k

    for k in range(M):
        rowk = key[k]
        for i in range(M):
            rowi = key[i]
            aik = rowi[k]
            if aik >= INF:
                continue
            key[i] = [x if x < aik + y else aik + y for x, y in zip(rowi, rowk)]

    alive_cnt = N - 1
    out = []

    if alive_cnt == 0:
        out.append("WIN on day 1 with %d!" % E)
        sys.stdout.write("\n".join(out) + "\n")
        return

    def merge_city(c):
        nonlocal alive_cnt
        lst_g = citygroups[c]
        live = [i for i in lst_g if alive[i]]
        tot = [i for i in live if ab[i] <= E]
        if len(tot) <= 1:
            citygroups[c] = live
            return
        s = 0
        for i in tot:
            s += ab[i]
        for i in tot:
            alive[i] = False
        nv = [i for i in live if alive[i]]
        nid = len(ab)
        city.append(c)
        ab.append(s)
        alive.append(True)
        nv.append(nid)
        citygroups[c] = nv
        byability.setdefault(s, []).append(nid)
        alive_cnt -= len(tot) - 1

    lst = -1
    f = 0
    while True:
        day = f + 1
        if day > D:
            out.append("Game over with %d." % E)
            break

        levels = sorted(byability)
        pos = bisect_right(levels, E)

        # ---- 判负：除刚打完的城市外，别处是否还有能力 <= E 的存活团体 ----
        any_ = False
        for idx in range(pos - 1, -1, -1):
            for gid in byability[levels[idx]]:
                if alive[gid] and city[gid] != lst:
                    any_ = True
                    break
            if any_:
                break
        if not any_:
            out.append("Lose on day %d with %d." % (day, E))
            break

        # ---- 选目标：能力最接近(<=E) -> 最近 -> 途径城市最少 -> 城市编号最小 ----
        tgt = -1
        tk = 0
        for idx in range(pos - 1, -1, -1):
            row = key[curcity]
            bk = INF
            bc = 0
            bb = -1
            for gid in byability[levels[idx]]:
                if not alive[gid]:
                    continue
                c = city[gid]
                if c == lst:
                    continue
                k = row[c]
                if k >= INF:
                    continue
                if bb < 0 or k < bk or (k == bk and c < bc):
                    bb = gid
                    bk = k
                    bc = c
            if bb >= 0:
                tgt = bb
                tk = bk
                break
        if tgt < 0:
            out.append("Game over with %d." % E)
            break

        tgtD = tk >> SH
        fightDay = day + tgtD
        if fightDay > D + 1:
            out.append("Game over with %d." % E)
            break
        if tgtD > 0:
            out.append("Move from %d to %d." % (curcity, city[tgt]))
        curcity = city[tgt]
        if fightDay > D:
            out.append("Game over with %d." % E)
            break

        # ---- 开打 ----
        lst = curcity
        E += ab[tgt]
        out.append("Get %d at %d on day %d." % (ab[tgt], curcity, fightDay))
        alive[tgt] = False
        alive_cnt -= 1
        f = fightDay
        if alive_cnt == 0:
            out.append("WIN on day %d with %d!" % (f, E))
            break
        merge_city(curcity)

        # ---- 次日若本城只剩这一个团且打得过，再打一场 ----
        nd = f + 1
        if nd > D:
            out.append("Game over with %d." % E)
            break
        only = -1
        cnt = 0
        for gid in citygroups[curcity]:
            if alive[gid]:
                cnt += 1
                only = gid
                if cnt > 1:
                    only = -1
                    break
        if only >= 0 and ab[only] <= E:
            E += ab[only]
            out.append("Get %d at %d on day %d." % (ab[only], curcity, nd))
            alive[only] = False
            alive_cnt -= 1
            f = nd
            if alive_cnt == 0:
                out.append("WIN on day %d with %d!" % (f, E))
                break

    sys.stdout.write("\n".join(out) + "\n")


main()
