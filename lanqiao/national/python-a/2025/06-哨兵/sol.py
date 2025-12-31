# 蓝桥杯 2025 国赛 Python A 组 · F · 哨兵
# 算法：B、C 距离为偶数时，其中点顶点即可作为与二者等距的 A；故答案即树上距离为偶数的
# 点对最大距离。树形 DP：每个子树返回相对根的最深偶/奇深度，在 LCA 处配对同奇偶分支；
# 复杂度 O(n)，n ≤ 5000 可过。
import sys

sys.setrecursionlimit(100000)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    g = [[] for _ in range(n + 1)]
    edges = data[1:]
    for i in range(0, len(edges), 2):
        u, v = int(edges[i]), int(edges[i + 1])
        g[u].append(v)
        g[v].append(u)

    ans = 0

    def dfs(u: int, fa: int):
        nonlocal ans
        # best[0] 各分支最深偶深度，best[1] 各分支最深奇深度；u 自身为偶深度 0
        best = [[0], []]
        de, do = 0, -1
        for v in g[u]:
            if v == fa:
                continue
            ce, co = dfs(v, u)
            # 子树内偶深度 +1 后变成父节点视角的奇深度，反之亦然
            if ce >= 0:
                o = ce + 1
                best[1].append(o)
                do = max(do, o)
            if co >= 0:
                e = co + 1
                best[0].append(e)
                de = max(de, e)
        # 同奇偶的两条分支配对，距离为两深度之和
        for p in (0, 1):
            best[p].sort(reverse=True)
            if len(best[p]) >= 2:
                ans = max(ans, best[p][0] + best[p][1])
            elif len(best[p]) == 1:
                ans = max(ans, best[p][0])
        return de, do

    if n >= 1:
        dfs(1, 0)
    print(ans)


if __name__ == "__main__":
    main()
