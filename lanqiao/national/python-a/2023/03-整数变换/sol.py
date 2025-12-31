# 蓝桥杯 2023 国赛 Python A 组 · C · 整数变换
# 算法：按题意模拟，每分钟 n <- n - digit_sum(n)，直到变为 0，统计分钟数。
# 复杂度 O(答案步数)；数位和用整数逐位累加，避免字符串转换的常数。
# 备注：n 最大 1e9，最坏路径约 2.5e7 步，纯 CPython 偏慢，官方提示建议 PyPy3 提交。
import sys


def digit_sum(x: int) -> int:
    s = 0
    while x:
        s += x % 10
        x //= 10
    return s


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    ans = 0
    while n:
        n -= digit_sum(n)
        ans += 1
    print(ans)


if __name__ == "__main__":
    main()
