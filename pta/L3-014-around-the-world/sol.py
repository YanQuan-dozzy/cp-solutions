import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    N = int(data[pos]); pos += 1

    sid_of = {}
    sname = []
    node_company = []
    node_station = []
    line_nodes = []

    for i in range(N):
        M = int(data[pos]); pos += 1
        ids = []
        for _ in range(M):
            s = data[pos]; pos += 1
            sid = sid_of.get(s)
            if sid is None:
                sid = len(sname)
                sid_of[s] = sid
                sname.append(s)
            node_company.append(i)
            node_station.append(sid)
            ids.append(len(node_company) - 1)
        line_nodes.append(ids)

    V = len(node_company)
    adj = [[] for _ in range(V)]

    def add_edge(u, v, ne, nt):
        adj[u].append((v, ne, nt))
        adj[v].append((u, ne, nt))

    for ids in line_nodes:
        for j in range(len(ids) - 1):
            add_edge(ids[j], ids[j + 1], 1, 0)

    groups = {}
    for u in range(V):
        groups.setdefault(node_station[u], []).append(u)
    for s, g in groups.items():
        k = len(g)
        for a in range(k):
            u = g[a]
            cu = node_company[u]
            for b in range(a + 1, k):
                v = g[b]
                t = 0 if cu == node_company[v] else 1
                add_edge(u, v, 0, t)

    K = int(data[pos]); pos += 1
    INF = 10 ** 9
    out = []

    for _ in range(K):
        sa = data[pos]; sb = data[pos + 1]; pos += 2
        s_start = sid_of.get(sa, -1)
        s_end = sid_of.get(sb, -1)

        if s_start < 0 or s_end < 0:
            out.append("Sorry, no line is available.")
            continue
        if s_start == s_end:
            out.append("0")
            continue

        dist_e = [INF] * V
        dist_t = [INF] * V
        parent = [-1] * V
        pq = []
        for u in groups[s_start]:
            dist_e[u] = 0
            dist_t[u] = 0
            pq.append((0, 0, u))
        heapq.heapify(pq)

        while pq:
            de, dt, u = heapq.heappop(pq)
            if de != dist_e[u] or dt != dist_t[u]:
                continue
            for v, ne_w, nt_w in adj[u]:
                ne = de + ne_w
                nt = dt + nt_w
                if ne < dist_e[v] or (ne == dist_e[v] and nt < dist_t[v]):
                    dist_e[v] = ne
                    dist_t[v] = nt
                    parent[v] = u
                    heapq.heappush(pq, (ne, nt, v))

        best = -1
        for u in groups[s_end]:
            if best == -1 or dist_e[u] < dist_e[best] or (
                    dist_e[u] == dist_e[best] and dist_t[u] < dist_t[best]):
                best = u

        if best == -1 or dist_e[best] == INF:
            out.append("Sorry, no line is available.")
            continue

        path = []
        u = best
        while u != -1:
            path.append(u)
            u = parent[u]
        path.reverse()

        legs = []
        P = len(path)
        i = 0
        while i + 1 < P:
            u = path[i]
            v = path[i + 1]
            if node_station[u] == node_station[v]:
                i += 1
                continue
            company = node_company[u]
            frm = node_station[u]
            j = i
            while (j + 1 < P and
                   node_station[path[j]] != node_station[path[j + 1]] and
                   node_company[path[j]] == company):
                j += 1
            to = node_station[path[j]]
            legs.append((company, frm, to))
            i = j

        merged = []
        for leg in legs:
            if merged and merged[-1][0] == leg[0] and merged[-1][2] == leg[1]:
                merged[-1] = (merged[-1][0], merged[-1][1], leg[2])
            else:
                merged.append(leg)

        out.append(str(dist_e[best]))
        for company, frm, to in merged:
            out.append("Go by the line of company #%d from %s to %s." % (
                company + 1, sname[frm].decode(), sname[to].decode()))

    sys.stdout.write("\n".join(out) + "\n")


main()
