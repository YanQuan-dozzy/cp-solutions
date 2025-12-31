# 蓝桥杯 2023 国赛 Python A 组 · H · 彩色二叉树
# 题意：完全二叉树（编号 1 为根，结点 u 的父亲为 u//2，左右孩子为 2u、2u+1）。
# 操作 1：把与结点 x 距离 ≤ y 的所有结点染成颜色 z；操作 2：查询结点 x 的颜色。
# 本实现按操作顺序模拟：每次染色在树上做一次半径 y 的 BFS，沿途覆盖颜色；查询直接取色值。
# 注意：该模拟在最坏情况下单次染色可能遍历整棵树，n=1e6、q=2e5 时复杂度不足满分，
# 仅保证样例与小规模数据正确；满分需要离线反序 + 并查集跳过已染色结点等优化。
import sys
from collections import deque


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    q = int(data[1])
    color = [0] * (n + 1)
    out = []
    idx = 2
    for _ in range(q):
        op = int(data[idx])
        if op == 1:
            x = int(data[idx + 1])
            y = int(data[idx + 2])
            z = int(data[idx + 3])
            idx += 4
            visited = {x}
            dq = deque([(x, 0)])
            while dq:
                u, d = dq.popleft()
                color[u] = z
                if d == y:
                    continue
                for v in (u // 2, 2 * u, 2 * u + 1):
                    if 1 <= v <= n and v not in visited:
                        visited.add(v)
                        dq.append((v, d + 1))
        else:
            x = int(data[idx + 1])
            idx += 2
            out.append(str(color[x]))

    sys.stdout.write("\n".join(out))
    if out:
        sys.stdout.write("\n")


if __name__ == "__main__":
    main()
