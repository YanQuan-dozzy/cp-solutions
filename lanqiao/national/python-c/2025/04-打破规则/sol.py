# 蓝桥杯 2025 国赛 Python C 组 · D · 打破规则
# 原规则：三针长度互异，且从大到小排第二的是 A 或 C（即 B 不是中位）。
# 打破规则：出现两针相等，或中位变成 B。每次只能把某针长度 -1（保持正整数）。
# 若初始已打破直接答案 0；规则成立时 B 必为最大或最小，最省的打破方式是把
# 某两针调到相等（把偏大的那根降下来），代价即两针长度之差，取三者最小。
# 复杂度 O(1)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    a, b, c = int(data[0]), int(data[1]), int(data[2])

    distinct = a != b and a != c and b != c
    med = a + b + c - min(a, b, c) - max(a, b, c)
    holds = distinct and (med == a or med == c)

    if not holds:
        print(0)
        return

    print(min(abs(a - b), abs(a - c), abs(b - c)))


if __name__ == "__main__":
    main()
