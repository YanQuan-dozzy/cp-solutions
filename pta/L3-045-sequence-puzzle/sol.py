import sys
from collections import deque

MOD = 998244353


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    T = int(data[p]); p += 1
    out = []

    for _ in range(T):
        n = int(data[p]); p += 1
        a = [0] * n
        indeg = [0] * n
        ch = [[] for _ in range(n)]
        for i in range(n):
            a[i] = int(data[p]) - 1
            p += 1
            indeg[a[i]] += 1
            ch[a[i]].append(i)

        # 剥叶子：孩子先于父亲出队
        order = []
        dq = deque(i for i in range(n) if indeg[i] == 0)
        while dq:
            u = dq.popleft()
            order.append(u)
            v = a[u]
            indeg[v] -= 1
            if indeg[v] == 0:
                dq.append(v)

        onCycle = bytearray([1]) * n
        for u in order:
            onCycle[u] = 0

        S = [None] * n
        for u in order:
            F = [1] * n
            for c in ch[u]:
                sc = S[c]
                for q in range(n):
                    F[q] = F[q] * sc[q] % MOD
            Su = [0] * n
            for r in range(n):
                q = a[r]
                v = Su[q] + F[r]
                if v >= MOD:
                    v -= MOD
                Su[q] = v
            S[u] = Su

        # 找所有环
        vis = bytearray(n)
        pos = [0] * n
        cycles = []
        for i in range(n):
            if onCycle[i] and not vis[i]:
                cyc = []
                u = i
                while not vis[u]:
                    vis[u] = 1
                    pos[u] = len(cyc)
                    cyc.append(u)
                    u = a[u]
                cycles.append(cyc)

        ans = 1
        for cyc in cycles:
            L = len(cyc)
            W = 0
            for dc in cycles:
                M = len(dc)
                if L % M:
                    continue
                for t in dc:
                    base = pos[t]
                    ways = 1
                    for j in range(L):
                        cj = cyc[j]
                        tj = dc[(base + j) % M]
                        for k in ch[cj]:
                            if onCycle[k]:
                                continue
                            ways = ways * S[k][tj] % MOD
                    W += ways
                    if W >= MOD:
                        W -= MOD
            ans = ans * (W % MOD) % MOD

        out.append(str(ans % MOD))

    sys.stdout.write("\n".join(out) + "\n")


main()
