# 蓝桥杯 2023 国赛 Python B 组 · F · 翻转
# 算法：两状态线性 DP。f0/f1 表示处理到当前工件、当前工件不翻转 / 翻转时的最短拼接长度。
# 相邻两工件首尾字符相同则融合一处（长度少算 1）。每个工件两种朝向：
# 不翻转为 (首, 尾)=(s[0], s[1])，翻转为 (s[1], s[0])。
# 复杂度 O(n)，n ≤ 1e5。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    words = [x.decode() for x in data[1:1 + n]]
    if n == 0:
        print(0)
        return

    f0 = f1 = 2  # 第一件工件无论是否翻转，长度都是 2
    for i in range(1, n):
        prev, cur = words[i - 1], words[i]
        # 当前不翻转：首字符 cur[0]，尾字符 cur[1]
        n0 = min(
            f0 + (1 if prev[1] == cur[0] else 2),
            f1 + (1 if prev[0] == cur[0] else 2),
        )
        # 当前翻转：首字符 cur[1]，尾字符 cur[0]
        n1 = min(
            f0 + (1 if prev[1] == cur[1] else 2),
            f1 + (1 if prev[0] == cur[1] else 2),
        )
        f0, f1 = n0, n1

    print(min(f0, f1))


if __name__ == "__main__":
    main()
