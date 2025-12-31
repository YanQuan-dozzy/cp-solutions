# 蓝桥杯 2025 省赛 Python A 组 · D · 最大数字
# 算法：总位数固定，按「a+b > b+a」排序后拼接，再整体转十进制；复杂度 O(n log n + 位数²/字长)
import sys
from functools import cmp_to_key


def cmp(a, b):
    if a + b > b + a:
        return -1
    if a + b < b + a:
        return 1
    return 0


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    parts = [bin(i)[2:] for i in range(1, n + 1)]
    parts.sort(key=cmp_to_key(cmp))
    bits = "".join(parts)
    # 拼接后约 1.4e5 位二进制 ≈ 4.3 万位十进制，超过 Python 3.11 默认的 4300 位转换限制
    if hasattr(sys, "set_int_max_str_digits"):
        sys.set_int_max_str_digits(0)
    print(int(bits, 2))


if __name__ == "__main__":
    main()
