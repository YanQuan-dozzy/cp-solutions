# 蓝桥杯 2026 国赛 Python B 组 · E · 稳定史莱姆
# 体重为 3 倍数的史莱姆必须一路分裂到不含因子 3 为止。同一体重值 W 只需施法一次
# （一次施法会把当前所有 W 同时分裂）。因此最少施法次数 = 所有分裂链上出现过的、
# 能被 3 整除的体重值的去重个数。
# 对每个 a_i 反复除以 3，把除尽前的每个值加入集合。时间复杂度 O(N log a_i)，空间 O(链上不同值数)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    vals = map(int, data[1:1 + n])

    seen = set()
    for a in vals:
        while a % 3 == 0:
            seen.add(a)
            a //= 3
    print(len(seen))


if __name__ == "__main__":
    main()
