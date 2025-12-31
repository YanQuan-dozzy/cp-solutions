# 蓝桥杯 2023 国赛 Python A 组 · F · 走方格
# 算法：无权图最短路，BFS。每格可向下/向右走 1 秒，也可在同一行内向右跳到任意
# 严格递减段内的位置、向左跳到任意严格递增段内的位置，均花 1 秒。
# 预处理每行每个位置向右/向左能跳到的最远下标；BFS 扩展跳跃区间时用并查集
# （后继/前驱指针）跳过已访问格子，保证每个格子只入队一次，避免 O(N^3) 的重复扫描。
# 复杂度 O(N^2 α(N))，空间 O(N^2)。
import sys
from collections import deque
from array import array


def main() -> None:
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    H = [list(map(int, data[1 + i * N:1 + (i + 1) * N])) for i in range(N)]
    if N == 1:
        print(0)
        return

    # right[r][c]：从 (r,c) 向右严格递减能到达的最远列；left[r][c]：向左严格递增能到达的最远列
    right = [[0] * N for _ in range(N)]
    left = [[0] * N for _ in range(N)]
    for r in range(N):
        row = H[r]
        right[r][N - 1] = N - 1
        for c in range(N - 2, -1, -1):
            right[r][c] = right[r][c + 1] if row[c] > row[c + 1] else c
        left[r][0] = 0
        for c in range(1, N):
            left[r][c] = left[r][c - 1] if row[c] > row[c - 1] else c

    nxt = [array('i', range(N + 1)) for _ in range(N)]   # 后继：下一个未访问列
    prv = [array('i', range(-1, N - 1)) for _ in range(N)]  # 前驱：上一个未访问列

    def find_next(r: int, x: int) -> int:
        if x >= N:
            return N
        p = nxt[r]
        while p[x] != x:
            p[x] = p[p[x]]
            x = p[x]
        return x

    def find_prev(r: int, x: int) -> int:
        if x < 0:
            return -1
        p = prv[r]
        root = x
        while root >= 0 and p[root] != root:
            root = p[root]
        if root < 0:
            root = -1
        while x >= 0 and p[x] != x:
            nxt = p[x]
            p[x] = root
            x = nxt
        return root

    dist = [[-1] * N for _ in range(N)]
    q = deque()
    dist[0][0] = 0
    q.append((0, 0))

    def visit(r: int, c: int, d: int) -> None:
        dist[r][c] = d
        nxt[r][c] = find_next(r, c + 1)
        prv[r][c] = find_prev(r, c - 1)

    while q:
        r, c = q.popleft()
        d = dist[r][c]
        if r == N - 1 and c == N - 1:
            break

        if r + 1 < N and dist[r + 1][c] < 0:
            visit(r + 1, c, d + 1)
            q.append((r + 1, c))
        if c + 1 < N and dist[r][c + 1] < 0:
            visit(r, c + 1, d + 1)
            q.append((r, c + 1))

        # 向右跳跃区间 (c, right[r][c]]
        x = find_next(r, c + 1)
        while x <= right[r][c]:
            visit(r, x, d + 1)
            q.append((r, x))
            x = find_next(r, x + 1)
        # 向左跳跃区间 [left[r][c], c)
        x = find_prev(r, c - 1)
        while x >= left[r][c]:
            visit(r, x, d + 1)
            q.append((r, x))
            x = find_prev(r, x - 1)

    print(dist[N - 1][N - 1])


if __name__ == "__main__":
    main()
