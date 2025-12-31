# 蓝桥杯 2024 国赛 Python B 组 · E · 马与象
# 算法：把「马位置 + 象位置」作为联合状态做 BFS。马走日 8 个方向，象走田 4 个方向；
# 任一方都可连续走步，故不设回合。某方移动后落到另一方位置即被吃掉，返回步数；BFS 保证最少。
# 状态数 O((N+1)^4)，N ≤ 50。
import sys
from collections import deque

KNIGHT = ((1, 2), (1, -2), (-1, 2), (-1, -2),
          (2, 1), (2, -1), (-2, 1), (-2, -1))
ELEPHANT = ((2, 2), (2, -2), (-2, 2), (-2, -2))


def main() -> None:
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    hx, hy, ex, ey = (int(data[1]), int(data[2]), int(data[3]), int(data[4]))
    M = N + 1

    def encode(a, b, c, d):
        return (((a * M + b) * M + c) * M + d)

    visited = {encode(hx, hy, ex, ey)}
    q = deque([(hx, hy, ex, ey, 0)])

    def inside(x, y):
        return 0 <= x <= N and 0 <= y <= N

    while q:
        hx, hy, ex, ey, step = q.popleft()
        # 马走日
        for dx, dy in KNIGHT:
            nx, ny = hx + dx, hy + dy
            if inside(nx, ny):
                if (nx, ny) == (ex, ey):
                    print(step + 1)
                    return
                code = encode(nx, ny, ex, ey)
                if code not in visited:
                    visited.add(code)
                    q.append((nx, ny, ex, ey, step + 1))
        # 象飞田
        for dx, dy in ELEPHANT:
            nx, ny = ex + dx, ey + dy
            if inside(nx, ny):
                if (nx, ny) == (hx, hy):
                    print(step + 1)
                    return
                code = encode(hx, hy, nx, ny)
                if code not in visited:
                    visited.add(code)
                    q.append((hx, hy, nx, ny, step + 1))

    print(-1)


if __name__ == "__main__":
    main()
