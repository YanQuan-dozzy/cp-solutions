# 蓝桥杯 2023 国赛 Python A 组 · E · 火车运输
# 算法：二维 01 背包。f[j] 是一个整数位集，第 k 位为 1 表示“车厢 1 装 j、车厢 2 装 k”可达。
# 对每件钢材 w 有三种选择：放入车厢 1（j 方向转移）、放入车厢 2（k 方向位移）、不装。
# 用 Python 大整数位集代替二维布尔数组，把内层 k 循环压成位运算，避免 O(N·A·B) 的 Python 常数。
# 复杂度 O(N·A) 次大整数位运算；空间 O(A) 个位集。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    A = int(data[1])
    B = int(data[2])
    weights = list(map(int, data[3:3 + n]))

    mask_b = (1 << (B + 1)) - 1
    f = [0] * (A + 1)
    f[0] = 1  # (0, 0) 可达

    for w in weights:
        for j in range(A, -1, -1):
            old = f[j]
            nxt = old
            if j >= w:                      # 放入车厢 1
                nxt |= f[j - w]
            nxt |= (old << w) & mask_b      # 放入车厢 2
            f[j] = nxt

    ans = 0
    for j in range(A + 1):
        bits = f[j]
        for k in range(B + 1):
            if (bits >> k) & 1:
                ans = max(ans, j + k)
    print(ans)


if __name__ == "__main__":
    main()
