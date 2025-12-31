# 蓝桥杯 2026 省赛 Python B 组 · D · 密室逃脱开关谜题
# 算法：开关 i 只与 i mod m 有关，问题化为选取若干「边 (r,2r)」使所有灯被切换奇数次；
#       偶数 m 时答案是 m - lowbit(m)，奇数 m 时用置换环判定后答案为 (m+1)/2；复杂度 O(sqrt(m) + log m)
import sys


def prime_factors(x: int):
    res = []
    d = 2
    while d * d <= x:
        if x % d == 0:
            res.append(d)
            while x % d == 0:
                x //= d
        d += 1
    if x > 1:
        res.append(x)
    return res


def solve(n: int, m: int) -> int:
    # 编号 >= m 的开关与前面的完全重复，真正可用的是 min(n, m) 个
    if n > m:
        n = m
    # 第 m-1 盏灯只能被第 m-1 个开关切换（m 偶数时），m 奇数时第 m-2 盏灯还要靠第 m-1 个开关
    if n < m - (m & 1):
        return -1

    if m % 2 == 0:
        # 记 v(x) 为 x 中因子 2 的个数：v(i) >= v(m) 的开关不必按，共 m/lowbit(m) 个
        low = m & (-m)
        return m - m // low

    # m 奇数：i -> 2i mod m 是置换，每个环长必须为偶数
    for p in prime_factors(m):
        e = p - 1
        while e % 2 == 0:
            e //= 2
        if pow(2, e, p) == 1:      # 环长为奇数，无解
            return -1
    return (m + 1) // 2


def main() -> None:
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    out = []
    p = 1
    for _ in range(t):
        n = int(data[p]); m = int(data[p + 1]); p += 2
        out.append(str(solve(n, m)))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
