# 蓝桥杯 2025 国赛 Python C 组 · C · 铺设能源管道
# 找 M ≥ N，使 M 的数位和最小；数位和相同时取最小的 M。
# 正整数数位和最小为 1，而数位和为 1 的正整数恰为 10 的幂（1,10,100,…），
# 因此答案就是不小于 N 的最小 10 的幂。复杂度 O(log N)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = 1
    while m < n:
        m *= 10
    print(m)


if __name__ == "__main__":
    main()
