# 蓝桥杯 2025 国赛 Python B 组 · E · 三角形构造
# 三条边为 x, y, z = x | y。因 z ≥ x 且 z ≥ y，后两个三角不等式自动成立；
# 只需 x + y > z。由恒等式 x | y = x + y - (x & y)，得 x + y > x|y  ⇔  x & y ≠ 0。
# 即统计 1..x 中与 x 按位与非零的 y 的个数：用 x 减去 y & x = 0 的个数。
# 数位 DP（按位紧约束 tight/loose）统计 [0, x] 中 y & x = 0 的数量，再减去 y=0。
# 复杂度 O(log x)，可处理 x ≤ 1e16。
import sys


def main() -> None:
    x = int(sys.stdin.buffer.read().split()[0])
    loose, tight = 0, 1
    for i in range(x.bit_length() - 1, -1, -1):
        xi = (x >> i) & 1
        if xi == 1:
            # x 该位为 1，y 该位必须为 0；原来紧约束的分支变为松约束
            loose += tight
            tight = 0
        else:
            # x 该位为 0，y 可取 0 或 1；取 1 则由紧变松
            loose = 2 * loose + tight
    cnt0 = loose + tight  # 包含 y = 0
    print(x - cnt0 + 1)


if __name__ == "__main__":
    main()
