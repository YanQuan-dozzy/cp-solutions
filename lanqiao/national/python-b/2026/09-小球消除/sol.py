# 蓝桥杯 2026 国赛 Python B 组 · I · 小球消除
# 区间 DP。删除规则：连续三球 a ? a 可同时删去；可在任意位置插入任意颜色的球。
# 状态：
#   f[l][r]  = 把区间 [l,r] 全部消除所需的最少插入数；
#   u[l][r]  = 把区间消到只剩一个球（留作外层三元组的中间球）所需的最少插入数。
# 转移（考察包含左端点 l 的三元组）：
#   1. l 与同色原球 j 配成一对外层：内部 [l+1,j-1] 消到只剩中间球 u[...]，
#      后缀 [j+1,r] 独立消除；内部为空时需插入一个中间球（代价 1）；
#   2. l 作为外层，另一侧外层用插入球补足：选 m 作中间，左右各自消除，插入 1 个外层球。
#   u[l][r]：枚举幸存者 m，两侧分别消除。
# （两段拼接的情形已被转移 1 的后缀 f[j+1][r] 覆盖，无需单独的分裂转移。）
# 每组数据 O(N^3)，N<=300；空间 O(N^2)。
import sys

INF = 10**9


def solve_one(c: list) -> int:
    n = len(c)
    f = [[INF] * n for _ in range(n)]
    u = [[INF] * n for _ in range(n)]
    for i in range(n):
        f[i][i] = 2  # 单个原球：需补两个同色外层
        u[i][i] = 0

    for length in range(2, n + 1):
        for l in range(0, n - length + 1):
            r = l + length - 1
            best = INF

            # 1. l 与同色原球 j 配对为外层
            for j in range(l + 1, r + 1):
                if c[j] == c[l]:
                    mid = 1 if j == l + 1 else u[l + 1][j - 1]
                    suf = f[j + 1][r] if j < r else 0
                    v = mid + suf
                    if v < best:
                        best = v

            # 2. l 为外层，另一侧外层插入；m 为该三元组中间球
            for m in range(l + 1, r + 1):
                left = f[l + 1][m - 1] if m > l + 1 else 0
                right = f[m + 1][r] if m < r else 0
                v = left + right + 1
                if v < best:
                    best = v

            f[l][r] = best

            # u：枚举留下的幸存者 m
            bu = INF
            for m in range(l, r + 1):
                left = f[l][m - 1] if m > l else 0
                right = f[m + 1][r] if m < r else 0
                v = left + right
                if v < bu:
                    bu = v
            u[l][r] = bu

    return f[0][n - 1]


def main() -> None:
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    pos = 1
    out = []
    for _ in range(t):
        n = int(data[pos]); _c = int(data[pos + 1])
        pos += 2
        colors = [int(x) for x in data[pos:pos + n]]
        pos += n
        out.append(str(solve_one(colors)))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
