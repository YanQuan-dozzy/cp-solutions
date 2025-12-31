# 蓝桥杯 2024 国赛 Python B 组 · I · 设计
# 算法：操作 2 是「拆除最后修建且尚未拆除的边」，即并查集的栈式回滚。按大小合并（不做路径压缩），
# 每次真正合并记录被改动的子根与原大小；回滚到快照即可。find 为 O(log n)，整体 O(m log n)。
import sys


def find(parent, x):
    while parent[x] != x:
        x = parent[x]
    return x


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    parent = list(range(n + 1))
    size = [1] * (n + 1)
    history = []   # 每次修建对应的回滚记录；空合并记 None
    edges = []     # 尚未拆除的边栈
    out = []
    idx = 2

    for _ in range(m):
        op = int(data[idx])
        idx += 1
        if op == 1:
            x = int(data[idx])
            y = int(data[idx + 1])
            idx += 2
            rx = find(parent, x)
            ry = find(parent, y)
            if rx != ry:
                if size[rx] < size[ry]:
                    rx, ry = ry, rx
                history.append((ry, rx, size[rx]))
                parent[ry] = rx
                size[rx] += size[ry]
            else:
                history.append(None)
            edges.append((x, y))
        elif op == 2:
            if edges:
                edges.pop()
                rec = history.pop()
                if rec is not None:
                    ry, rx, old_size = rec
                    parent[ry] = ry
                    size[rx] = old_size
        else:
            x = int(data[idx])
            y = int(data[idx + 1])
            idx += 2
            out.append("Yes" if find(parent, x) == find(parent, y) else "No")

    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
