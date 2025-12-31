# 蓝桥杯 2024 省赛 Python B 组 · G · 缴纳过路费
# 算法：最小瓶颈路 = Kruskal 中两点被连通时的边权；边权 <= X 时累计连通块内点对数做差；复杂度 O(M log M)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, m, L, R = int(data[0]), int(data[1]), int(data[2]), int(data[3])
    edges = []
    p = 4
    for _ in range(m):
        u = int(data[p]); v = int(data[p + 1]); w = int(data[p + 2])
        p += 3
        edges.append((w, u, v))
    edges.sort()

    def count_pairs(limit: int) -> int:
        """只保留边权 <= limit 的边，统计能互相到达的点对数"""
        parent = list(range(n + 1))
        size = [1] * (n + 1)

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        total = 0
        for w, u, v in edges:
            if w > limit:
                break
            ru, rv = find(u), find(v)
            if ru != rv:
                total += size[ru] * size[rv]     # 合并时新增的点对数
                parent[ru] = rv
                size[rv] += size[ru]
        return total

    print(count_pairs(R) - count_pairs(L - 1))


if __name__ == "__main__":
    main()
