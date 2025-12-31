# 蓝桥杯 2023 国赛 Python B 组 · G · 最大阶梯
# 算法：同色阶梯 DP。right[i][j] 为同行向右连续同色格数；dp0/dp1 分别统计底对齐、
# 左右递增 / 递减两种朝向的最大阶梯阶数。转移：当前格上方相邻格必须同色，
# 阶梯阶数取「同行右延长度」与「上方子阶梯阶数 +1」的较小值。
# 网格上下翻转后再跑一遍，覆盖顶对齐的两种朝向。复杂度 O(H^2)，H ≤ 1000。
import sys


def max_stair(grid) -> int:
    H = len(grid)
    right = [[1] * H for _ in range(H)]
    for i in range(H):
        for j in range(H - 2, -1, -1):
            if grid[i][j] == grid[i][j + 1]:
                right[i][j] = right[i][j + 1] + 1

    dp0 = [[0] * H for _ in range(H)]
    dp1 = [[0] * H for _ in range(H)]
    best = 1

    for i in range(H):
        for j in range(H):
            if i == 0:
                dp0[i][j] = dp1[i][j] = 1
            else:
                # 递增朝向：上方子阶梯位于右上一格
                if j + 1 < H and grid[i - 1][j + 1] == grid[i][j]:
                    dp0[i][j] = min(right[i][j], 1 + dp0[i - 1][j + 1])
                else:
                    dp0[i][j] = 1
                # 递减朝向：上方子阶梯位于正上方一格
                if grid[i - 1][j] == grid[i][j]:
                    dp1[i][j] = min(right[i][j], 1 + dp1[i - 1][j])
                else:
                    dp1[i][j] = 1
            best = max(best, dp0[i][j], dp1[i][j])
    return best


def main() -> None:
    data = sys.stdin.buffer.read().split()
    H = int(data[0])
    grid = [list(map(int, data[1 + i * H:1 + (i + 1) * H])) for i in range(H)]
    flipped = grid[::-1]
    print(max(max_stair(grid), max_stair(flipped)))


if __name__ == "__main__":
    main()
