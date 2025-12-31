import sys

C = 62


def id_of(ch):
    if ch.isdigit():
        return ord(ch) - ord('0')
    if 'a' <= ch <= 'z':
        return 10 + ord(ch) - ord('a')
    return 36 + ord(ch) - ord('A')


def main():
    data = sys.stdin.read().split()
    target = data[0]
    n = int(data[1])
    raw = data[2:2 + n]

    need = [0] * C
    for ch in target:
        need[id_of(ch)] += 1

    avail = [0] * C
    for s in raw:
        for ch in s:
            avail[id_of(ch)] += 1
    missing = sum(need[c] - avail[c] for c in range(C) if avail[c] < need[c])
    if missing:
        sys.stdout.write(f"No {missing}\n")
        return

    cnts = []
    lenv = []
    for s in raw:
        v = [0] * C
        for ch in s:
            c = id_of(ch)
            if v[c] < need[c]:
                v[c] += 1
        if any(v):
            cnts.append(v)
            lenv.append(len(s))

    m = len(cnts)
    banned = [False] * m

    # 颜色 c 的「每颗珠子最低单价」
    unit_lb = [0.0] * C
    for c in range(C):
        if not need[c]:
            continue
        best = float('inf')
        for i in range(m):
            if cnts[i][c]:
                best = min(best, lenv[i] / cnts[i][c])
        unit_lb[c] = 0.0 if best > 1e17 else best

    have = [0] * C

    def deficit():
        return sum(need[c] - have[c] for c in range(C) if have[c] < need[c])

    bestv = 10 ** 18

    # 贪心上界
    ord_idx = sorted(range(m), key=lambda i: -sum(cnts[i]) / lenv[i])
    used = [False] * m
    have = [0] * C
    cost = 0
    improved = True
    while improved:
        improved = False
        for i in ord_idx:
            if used[i]:
                continue
            before = deficit()
            for c in range(C):
                have[c] += cnts[i][c]
            if deficit() < before:
                cost += lenv[i]
                used[i] = True
                improved = True
            else:
                for c in range(C):
                    have[c] -= cnts[i][c]
            if deficit() == 0:
                break
    if deficit() == 0:
        bestv = cost
    have = [0] * C

    sys.setrecursionlimit(100000)

    def dfs(cost):
        nonlocal bestv
        if cost >= bestv:
            return
        d = deficit()
        if d == 0:
            bestv = cost
            return
        lb = cost + d
        for c in range(C):
            df = need[c] - have[c]
            if df > 0:
                lb = max(lb, cost + df * unit_lb[c])
        if lb >= bestv:
            return
        # 最受约束的缺色
        color = -1
        cand = 10 ** 9
        for c in range(C):
            if have[c] >= need[c]:
                continue
            tot = 0
            for i in range(m):
                if tot >= cand:
                    break
                if not banned[i] and cnts[i][c]:
                    tot += 1
            if tot < cand:
                cand = tot
                color = c
                if not cand:
                    break
        if not cand:
            return
        for i in range(m):
            if banned[i] or not cnts[i][color]:
                continue
            if cost + lenv[i] >= bestv:
                continue
            banned[i] = True
            for c in range(C):
                have[c] += cnts[i][c]
            dfs(cost + lenv[i])
            for c in range(C):
                have[c] -= cnts[i][c]
            banned[i] = False

    dfs(0)
    sys.stdout.write(f"Yes {bestv - len(target)}\n")


main()
