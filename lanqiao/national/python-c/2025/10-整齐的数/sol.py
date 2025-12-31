# 蓝桥杯 2025 国赛 Python C 组 · J · 整齐的数
# 统计 ≤ n 的非负整数中，相邻数位差的绝对值之和 ≤ m 的个数。
# 数位 DP：状态 (位置, 是否紧贴上界, 上一位数字, 累计差值)；无前导位用 -1 表示。
# 复杂度 O(len·2·11·(m+1)·10)，n ≤ 1e18，m ≤ 200。
import sys
from functools import lru_cache


def main() -> None:
    data = sys.stdin.buffer.read().split()
    digits = [int(ch) for ch in data[0].decode()]
    m = int(data[1])
    length = len(digits)

    @lru_cache(maxsize=None)
    def dfs(pos: int, tight: bool, last: int, cost: int) -> int:
        if cost > m:
            return 0
        if pos == length:
            return 1
        up = digits[pos] if tight else 9
        res = 0
        for d in range(up + 1):
            ncost = cost if last == -1 else cost + abs(d - last)
            nlast = -1 if (last == -1 and d == 0) else d
            res += dfs(pos + 1, tight and d == up, nlast, ncost)
        return res

    print(dfs(0, True, -1, 0))


if __name__ == "__main__":
    main()
