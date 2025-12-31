# 蓝桥杯 2025 国赛 Python B 组 · I · 刻痕
# 统计两条不相交（无公共点，含端点）刻痕的有序方案数。
# 刻痕实体 = 长度 1 的单格刻痕（方向不区分，一格算一个）+ 长度≥2 的水平段 + 长度≥2 的垂直段。
# 总数 T(T-1) 减去相交有序对：单格-横、单格-竖、横-竖、横-横、竖-竖五类。
# 逐行/逐列扫描连续 1 段，O(nm)；h(p) 用扁平 int 数组暂存供竖列汇总。
import sys
from array import array


def overlap_ordered(L: int) -> int:
    # 长度 L 的一段中，长度≥2 的子段里相交（共享格子）的有序对数
    P = L * (L - 1) // 2
    disjoint = 0
    for b in range(1, L):
        disjoint += (b - 1) * (L - b) * (L - b - 1) // 2
    return P * (P - 1) - 2 * disjoint


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    grid = [data[2 + i].decode() for i in range(n)]

    hcov = array('i', [0]) * (n * m)
    cells = 0
    h_long = 0
    sum_h = 0

    for i in range(n):
        row = grid[i]
        j = 0
        while j < m:
            if row[j] == '1':
                k = j
                while k < m and row[k] == '1':
                    k += 1
                L = k - j
                cells += L
                h_long += L * (L - 1) // 2
                for p in range(j, k):
                    pos = p - j + 1
                    h = pos * (L - pos + 1) - 1
                    hcov[i * m + p] = h
                    sum_h += h
                j = k
            else:
                j += 1

    v_long = 0
    sum_v = 0
    sum_hv = 0
    i_vv = 0
    for j in range(m):
        i = 0
        while i < n:
            if grid[i][j] == '1':
                k = i
                while k < n and grid[k][j] == '1':
                    k += 1
                L = k - i
                v_long += L * (L - 1) // 2
                i_vv += overlap_ordered(L)
                for p in range(i, k):
                    pos = p - i + 1
                    v = pos * (L - pos + 1) - 1
                    sum_v += v
                    sum_hv += hcov[p * m + j] * v
                i = k
            else:
                i += 1

    i_hh = 0
    for i in range(n):
        row = grid[i]
        j = 0
        while j < m:
            if row[j] == '1':
                k = j
                while k < m and row[k] == '1':
                    k += 1
                i_hh += overlap_ordered(k - j)
                j = k
            else:
                j += 1

    total = cells + h_long + v_long
    invalid = 2 * sum_h + 2 * sum_v + 2 * sum_hv + i_hh + i_vv
    print(total * (total - 1) - invalid)


if __name__ == "__main__":
    main()
