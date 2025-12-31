import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    k = int(data[idx]); idx += 1
    start = data[idx].decode(); idx += 1

    edges = []
    names = {start}
    for _ in range(k):
        a = data[idx].decode(); idx += 1
        b = data[idx].decode(); idx += 1
        edges.append((a, b))
        names.add(a)
        names.add(b)
    names.add("ROM")

    sorted_names = sorted(names)
    id_of = {v: i for i, v in enumerate(sorted_names)}
    V = len(sorted_names)

    adj = [[] for _ in range(V)]
    for a, b in edges:
        u, v = id_of[a], id_of[b]
        adj[u].append(v)
        adj[v].append(u)

    s_id = id_of[start]
    rom = id_of["ROM"]

    # canRom：从 ROM 出发 BFS
    can_rom = [False] * V
    can_rom[rom] = True
    q = deque([rom])
    while q:
        u = q.popleft()
        for v in adj[u]:
            if not can_rom[v]:
                can_rom[v] = True
                q.append(v)

    # reach：从起点出发，ROM 不扩展
    reach = [False] * V
    reach[s_id] = True
    q = deque([s_id])
    while q:
        u = q.popleft()
        if u == rom:
            continue
        for v in adj[u]:
            if not reach[v]:
                reach[v] = True
                q.append(v)

    on_path = [False] * V
    ways = 0

    sys.setrecursionlimit(100000)

    def dfs(u, vis):
        nonlocal ways
        for v in adj[u]:
            if (vis >> v) & 1:
                continue
            if not can_rom[v]:
                continue
            if v == rom:
                ways += 1
                for i in range(V):
                    if (vis >> i) & 1:
                        on_path[i] = True
                on_path[rom] = True
                continue
            dfs(v, vis | (1 << v))

    if can_rom[s_id]:
        dfs(s_id, 1 << s_id)

    ok = all(on_path[v] for v in range(V) if reach[v])
    sys.stdout.write(f"{'Yes' if ok else 'No'}\n{ways}\n")


main()
