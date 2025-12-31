# 蓝桥杯 2025 国赛 Python C 组 · H · 巡逻
# 算法：点分治统计所有长度恰为 k 条边的路径风险和。每次取连通块重心 c，
# 经过 c 的路径在不同分支间按深度配对（两侧深度和为 k），路径权值为两侧权值相加；
# 一端为 c 的路径单独计入。删去重心后递归各连通块。路径有序，无向风险和最后乘 2。
# 复杂度 O(n log n)。size/重心/收集均用迭代实现，避免链状大树递归爆栈。
import sys

sys.setrecursionlimit(100000)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    g = [[] for _ in range(n + 1)]
    e = data[2:]
    for i in range(0, len(e), 3):
        u, v, w = int(e[i]), int(e[i + 1]), int(e[i + 2])
        g[u].append((v, w))
        g[v].append((u, w))

    removed = [False] * (n + 1)
    sz = [0] * (n + 1)
    ans = [0]

    def size_dfs(root: int) -> int:
        # 迭代先序遍历，再逆序算子树大小
        order = []
        stack = [(root, 0)]
        while stack:
            u, fa = stack.pop()
            order.append((u, fa))
            for v, _ in g[u]:
                if v != fa and not removed[v]:
                    stack.append((v, u))
        for u, fa in reversed(order):
            s = 1
            for v, _ in g[u]:
                if v != fa and not removed[v]:
                    s += sz[v]
            sz[u] = s
        return len(order)

    def find_cent(root: int, total: int) -> int:
        u, fa = root, 0
        while True:
            nxt = 0
            for v, _ in g[u]:
                if v != fa and not removed[v] and sz[v] > total // 2:
                    nxt = v
                    break
            if nxt == 0:
                return u
            fa, u = u, nxt

    def collect(root: int, fa0: int, d0: int, w0: int, lst: list) -> None:
        stack = [(root, fa0, d0, w0)]
        while stack:
            u, fa, d, w = stack.pop()
            lst.append((d, w))
            for v, wt in g[u]:
                if v != fa and not removed[v]:
                    stack.append((v, u, d + 1, w + wt))

    def process(c: int) -> None:
        cnt, sw = {}, {}
        for v, wt in g[c]:
            if removed[v]:
                continue
            branch = []
            collect(v, c, 1, wt, branch)
            # 当前分支与之前已处理分支配对（不同分支，路径经过 c）
            for d, w in branch:
                need = k - d
                if need in cnt:
                    ans[0] += sw[need] + w * cnt[need]
            # 并入聚合表
            for d, w in branch:
                cnt[d] = cnt.get(d, 0) + 1
                sw[d] = sw.get(d, 0) + w
        # 一端为重心 c、另一端深度为 k 的路径
        if k in sw:
            ans[0] += sw[k]

    def decompose(start: int) -> None:
        total = size_dfs(start)
        c = find_cent(start, total)
        removed[c] = True
        process(c)
        for v, _ in g[c]:
            if not removed[v]:
                decompose(v)

    decompose(1)
    print(ans[0] * 2)


if __name__ == "__main__":
    main()
