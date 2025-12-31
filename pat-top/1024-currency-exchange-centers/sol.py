import sys


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    N = int(data[idx]); idx += 1
    M = int(data[idx]); idx += 1
    es = []
    for _ in range(M):
        u = int(data[idx]); idx += 1
        v = int(data[idx]); idx += 1
        c = data[idx].decode(); idx += 1
        fee = int(data[idx]); idx += 1
        es.append((fee, c, u, v))
    es.sort()                                # 费用升序、中心名字典序升序

    parent = list(range(N))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    used = set()
    picked = []
    total = 0

    i = 0
    while i < M:
        j = i
        while j < M and es[j][0] == es[i][0]:
            j += 1
        # 第一轮：优先复用已收集的中心
        for k in range(i, j):
            fee, c, u, v = es[k]
            if c not in used:
                continue
            a, b = find(u), find(v)
            if a != b:
                parent[a] = b
                picked.append(k)
                total += fee
        # 第二轮：新中心
        for k in range(i, j):
            fee, c, u, v = es[k]
            if c in used:
                continue
            a, b = find(u), find(v)
            if a != b:
                parent[a] = b
                picked.append(k)
                total += fee
                used.add(c)
        i = j

    picked.sort(key=lambda k: (es[k][1], es[k][0]))
    sys.stdout.write(f"{len(used)} {total}\n")
    for k in picked:
        fee, c, u, v = es[k]
        sys.stdout.write(f"{u} {v} {c} {fee}\n")


main()
