# 蓝桥杯 2023 省赛 Python B 组 · F · 树上选点
# 约束：任两点不相邻、与根距离互不相同（即每个深度至多选一个）。
# f[d] = 深度 >= d 能取得的最大权值和（允许跳过某层）。
# dp[v] = V[v] + max(f[d+2], 深度 d+1 上「不是 v 的孩子」的最大 dp)。
# 每层把 dp 降序排好，对每个 v 从上往下跳过自己的孩子（总跳过次数 O(n)）。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    par = [0] * (n + 1)
    depth = [0] * (n + 1)
    for v in range(2, n + 1):
        par[v] = int(data[v - 1])
    val = [0] * (n + 1)
    for i in range(1, n + 1):
        val[i] = int(data[n + i - 1])

    for v in range(2, n + 1):
        depth[v] = depth[par[v]] + 1       # F_i < i，可顺序求

    maxd = max(depth)
    by_depth = [[] for _ in range(maxd + 1)]
    for v in range(1, n + 1):
        by_depth[depth[v]].append(v)

    dp = [0] * (n + 1)
    f = [0] * (maxd + 3)                   # f[d]：深度 >= d 的最优值
    nxt_sorted = []                        # 深度 d+1 的 (dp, 结点) 降序
    for d in range(maxd, -1, -1):
        best_d = f[d + 1]                  # 跳过本层
        for v in by_depth[d]:
            best = 0
            for (dv, u) in nxt_sorted:
                if par[u] != v:            # 不能选自己的孩子
                    best = dv
                    break
            dp[v] = val[v] + max(best, f[d + 2] if d + 2 <= maxd + 1 else 0)
            if dp[v] > best_d:
                best_d = dp[v]
        f[d] = best_d
        nxt_sorted = sorted(((dp[v], v) for v in by_depth[d]), reverse=True)
    print(f[0])


if __name__ == "__main__":
    main()
