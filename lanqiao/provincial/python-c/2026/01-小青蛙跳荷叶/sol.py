# 蓝桥杯 2026 省赛 Python C 组 · A · 小青蛙跳荷叶
# 算法：在编号 1..2026 的荷叶上做 BFS（每步 −2/−1/+1/+2），求 2026 → 1021 的最短步数；复杂度 O(2026)
from collections import deque


def main() -> None:
    N, START, TARGET = 2026, 2026, 1021
    dist = [-1] * (N + 1)
    dist[START] = 0
    q = deque([START])
    while q:
        u = q.popleft()
        if u == TARGET:
            break
        for d in (1, -1, 2, -2):
            v = u + d
            if 1 <= v <= N and dist[v] == -1:
                dist[v] = dist[u] + 1
                q.append(v)
    print(dist[TARGET])


if __name__ == "__main__":
    main()
