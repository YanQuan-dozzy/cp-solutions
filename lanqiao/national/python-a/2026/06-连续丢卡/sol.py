# 蓝桥杯 2026 国赛 Python A 组 · F · 连续丢卡
# 算法：设丢失卡片为 a..a+L-1，丢失和 D = L(2a+L-1)/2。
# 由 T_n = n(n+1)/2 = S + D，得 D = T_n - S，且 D - L(L-1)/2 必须被 L 整除，
# 商 a 需满足 1 <= a 且 a+L-1 <= n。
# 可行 n 的窗口宽度只有 O(L)：下界由 T_n >= S+L(L+1)/2 给出，
# 上界由 D <= L(2n-L+1)/2 解出 n <= floor((2L-1+sqrt(1+8S))/2)，窗口内逐个判定。
# 复杂度：每组询问 O(L)，T<=1e5，L<=100。
import sys
from math import isqrt

MOD = 998244353


def min_n(target):
    """最小的 n 使 n(n+1)/2 >= target。"""
    if target <= 0:
        return 0
    r = isqrt(1 + 8 * target)
    n = (r - 1) // 2
    while n * (n + 1) // 2 < target:
        n += 1
    while (n - 1) * n // 2 >= target:
        n -= 1
    return n


def solve_one(S, L):
    lo_target = S + L * (L + 1) // 2
    n0 = min_n(lo_target)
    n1 = (2 * L - 1 + isqrt(1 + 8 * S)) // 2
    ans = 0
    for n in range(n0, n1 + 1):
        D = n * (n + 1) // 2 - S
        rem = D - L * (L - 1) // 2
        if rem % L != 0:
            continue
        a = rem // L
        if a >= 1 and a + L - 1 <= n:
            ans += n
    return ans % MOD


def main():
    data = sys.stdin.buffer.read().split()
    T = int(data[0])
    out = []
    pos = 1
    for _ in range(T):
        S = int(data[pos]); L = int(data[pos + 1])
        pos += 2
        out.append(str(solve_one(S, L)))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
