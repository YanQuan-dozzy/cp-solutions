# 蓝桥杯 2025 国赛 Python A 组 · I · 杨辉三角
# 算法：把杨辉三角旋转 45° 后记 M[x][y]=C(x+y,x)，按行递推；对称轴上的数计 1 次，
# 非对称轴上的数由对称性计 2 次；滚动数组压缩空间，数值超过 n 即截断。最后统计各 f(x) 的出现次数。
import sys
from collections import defaultdict


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    M = [[1] * n for _ in range(2)]
    count = defaultdict(int)

    for i in range(1, n):
        # 对称轴上的数：M[i][i] = 2 * M[i][i-1]
        num = M[1][i] = M[0][i] * 2
        if num > n:
            break
        count[num] += 1
        # 对称轴右侧的数，左侧由对称得到，故计 2 次
        for j in range(i + 1, n):
            num = M[1][j] = M[1][j - 1] + M[0][j]
            if num > n:
                break
            count[num] += 2
        M[0] = M[1].copy()

    stat = defaultdict(int)
    for x in range(2, n + 1):
        stat[count[x]] += 1
    for v in sorted(stat):
        print(v, stat[v])


if __name__ == "__main__":
    main()
