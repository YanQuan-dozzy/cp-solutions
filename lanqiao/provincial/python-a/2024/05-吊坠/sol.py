# 蓝桥杯 2024 省赛 Python A 组 · E · 吊坠
# 与 2024 省赛研究生组 D 题同题：两两求环形最长公共子串，再做最大生成树。
# 这里用「按长度建循环子串集合」的写法：每个串预存各长度的循环子串集合，两串从 m 往下找
# 第一个有交集的长度即为边权。整体 O(n^2 m^2) 但常数很小。
import sys


def cyclic_sets(s):
    m = len(s)
    d = s + s
    out = [None] * (m + 1)
    for L in range(1, m + 1):
        out[L] = {d[i:i + L] for i in range(m)}
    return out


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    ss = [data[2 + i].decode() for i in range(n)]
    sets = [cyclic_sets(s) for s in ss]

    def weight(i, j):
        for L in range(m, 0, -1):
            if sets[i][L] & sets[j][L]:
                return L
        return 0

    w = [[0] * n for _ in range(n)]
    for i in range(n):
        for j in range(i + 1, n):
            w[i][j] = w[j][i] = weight(i, j)

    # 最大生成树（Prim）
    used = [False] * n
    best = [0] * n
    ans = 0
    for it in range(n):
        v = max((i for i in range(n) if not used[i]), key=lambda i: best[i], default=0)
        used[v] = True
        if it:
            ans += best[v]
        for i in range(n):
            if not used[i] and w[v][i] > best[i]:
                best[i] = w[v][i]
    print(ans)


if __name__ == "__main__":
    main()
