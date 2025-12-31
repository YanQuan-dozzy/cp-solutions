# 1001 Battle Over Cities - Hard Version
# 与 sol.cpp 同算法：枚举被攻占城市，按代价升序做 Kruskal（已存在公路代价 0）。
# 复杂度 O(M log M + N·M·α(N))；N = 500、M 稠密时是本题最坏情形，
# Python 下属于「参考实现，规模上限下可能超时」。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    edges = []
    for _ in range(m):
        u = int(data[pos]); v = int(data[pos + 1])
        cost = int(data[pos + 2]); status = int(data[pos + 3])
        pos += 4
        if status == 1:
            cost = 0
        edges.append((cost, u, v))
    edges.sort()

    INF = 4 * 10 ** 18
    max_cost = -1
    answer = []

    for ban in range(1, n + 1):
        parent = list(range(n + 1))
        need = n - 2
        used = 0
        total = 0

        if need > 0:
            for cost, u, v in edges:
                if u == ban or v == ban:
                    continue
                a = u
                while parent[a] != a:
                    parent[a] = parent[parent[a]]
                    a = parent[a]
                b = v
                while parent[b] != b:
                    parent[b] = parent[parent[b]]
                    b = parent[b]
                if a != b:
                    parent[a] = b
                    total += cost
                    used += 1
                    if used == need:
                        break

        cost = total if (need <= 0 or used == need) else INF
        if cost > max_cost:
            max_cost = cost
            answer = [ban]
        elif cost == max_cost:
            answer.append(ban)

    if max_cost == 0:
        sys.stdout.write("0\n")
        return
    sys.stdout.write(" ".join(map(str, answer)) + "\n")


main()
