# 1013 Image Segmentation
# 与 sol.cpp 同算法：边权升序，w <= min(H(Cu),H(Cv)) 才合并（H = Int + c/|C|）。
# 输出时按分量的最小顶点排序（并查集根下标不可用作顺序）。O(E log E)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    nv = int(data[pos]); ne = int(data[pos + 1]); c_const = float(data[pos + 2])
    pos += 3

    edges = []
    for _ in range(ne):
        u = int(data[pos]); v = int(data[pos + 1]); w = int(data[pos + 2])
        pos += 3
        edges.append((w, u, v))
    edges.sort()

    parent = list(range(nv))
    size = [1] * nv
    maxw = [0] * nv
    conf = [c_const] * nv          # c / 1

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for w, u, v in edges:
        a = find(u)
        b = find(v)
        if a == b:
            continue
        if w <= (conf[a] if conf[a] < conf[b] else conf[b]):
            if size[a] < size[b]:
                a, b = b, a
            parent[b] = a
            size[a] += size[b]
            mw = maxw[a]
            if maxw[b] > mw:
                mw = maxw[b]
            if w > mw:
                mw = w
            maxw[a] = mw
            conf[a] = mw + c_const / size[a]

    comp = {}
    for v in range(nv):
        comp.setdefault(find(v), []).append(v)

    blocks = sorted(comp.values(), key=lambda b: b[0])
    sys.stdout.write("".join(" ".join(map(str, b)) + "\n" for b in blocks))


main()
