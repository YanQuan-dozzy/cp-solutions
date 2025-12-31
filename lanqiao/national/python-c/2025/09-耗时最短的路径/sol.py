# 蓝桥杯 2025 国赛 Python C 组 · I · 耗时最短的路径
# 双向边带时间窗 [s,e]，最多 k 次忽略时间窗；1 号结点时刻 0 出发，到 n 号最短耗时。
# Dijkstra 状态 (结点, 已用技能次数)，dist 记录最早到达时刻。
# 普通通过：可在结点停留等待到 max(t,s)，不晚于 e 则到达 max(t,s)+w；
# 忽略窗口：直接到达 t+w，技能次数 +1。复杂度 O((n+m)k log(nk))。
import sys
import heapq


def main() -> None:
    data = sys.stdin.buffer.read().split()
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    k = int(next(it))
    g = [[] for _ in range(n + 1)]
    for _ in range(m):
        u = int(next(it))
        v = int(next(it))
        w = int(next(it))
        s = int(next(it))
        e = int(next(it))
        g[u].append((v, w, s, e))
        g[v].append((u, w, s, e))

    INF = 10**30
    dist = [[INF] * (k + 1) for _ in range(n + 1)]
    dist[1][0] = 0
    pq = [(0, 1, 0)]

    while pq:
        t, u, used = heapq.heappop(pq)
        if t != dist[u][used]:
            continue
        for v, w, s, e in g[u]:
            # 忽略时间窗
            if used < k:
                nt = t + w
                if nt < dist[v][used + 1]:
                    dist[v][used + 1] = nt
                    heapq.heappush(pq, (nt, v, used + 1))
            # 普通通过，可停留等待到窗口起点
            enter = t if t >= s else s
            if enter <= e:
                nt = enter + w
                if nt < dist[v][used]:
                    dist[v][used] = nt
                    heapq.heappush(pq, (nt, v, used))

    ans = min(dist[n])
    print(-1 if ans == INF else ans)


if __name__ == "__main__":
    main()
