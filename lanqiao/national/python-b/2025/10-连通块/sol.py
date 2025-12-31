# 蓝桥杯 2025 国赛 Python B 组 · J · 连通块
# 原图是 n 个点的完全图，只删去了 m 条边。求剩余图的连通块。
# 维护一个尚未访问点集合；从起点 BFS，对当前点 u，所有不在 u 的删边邻接表中的
# 未访问点都与 u 直接相连，直接加入当前连通块。
# 用集合做未访问表，每个点只会被扫描/移除一次；复杂度近似 O(n + m)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    adj = [set() for _ in range(n + 1)]
    idx = 2
    for _ in range(m):
        u = int(data[idx])
        v = int(data[idx + 1])
        idx += 2
        adj[u].add(v)
        adj[v].add(u)

    unvisited = set(range(1, n + 1))
    comps = []

    while unvisited:
        start = unvisited.pop()
        queue = [start]
        comp = [start]
        while queue:
            u = queue.pop()
            if not unvisited:
                continue
            for v in list(unvisited):
                if v not in adj[u]:
                    unvisited.remove(v)
                    queue.append(v)
                    comp.append(v)
        comp.sort()
        comps.append(comp)

    comps.sort(key=lambda comp: comp[0])

    out = [str(len(comps))]
    for comp in comps:
        out.append(str(len(comp)) + " " + " ".join(map(str, comp)))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
