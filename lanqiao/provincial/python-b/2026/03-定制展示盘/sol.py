# 蓝桥杯 2026 省赛 Python B 组 · C · 定制展示盘
# 算法：n 为合数（且 n>=4）时答案就是 n，n 为素数时答案是 n+1，n<=3 时答案是 4；复杂度 O(T*sqrt(n))
import sys
from math import isqrt


def is_prime(x: int) -> bool:
    if x < 2:
        return False
    if x % 2 == 0:
        return x == 2
    i = 3
    while i * i <= x:
        if x % i == 0:
            return False
        i += 2
    return True


def solve(n: int) -> int:
    if n <= 3:
        return 4                 # 只能 2 * 2
    if is_prime(n):
        return n + 1             # n 只能是 1 * n，退而取 2 * ((n+1)/2)
    return n                     # 合数可拆成 a*b (a,b >= 2)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    out = []
    for i in range(1, t + 1):
        out.append(str(solve(int(data[i]))))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
