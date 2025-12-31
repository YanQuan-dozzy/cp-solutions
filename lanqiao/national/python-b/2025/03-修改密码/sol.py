# 蓝桥杯 2025 国赛 Python B 组 · C · 修改密码
# 只有 O / o / 0 三类字符可以互相替换，其余字符的类型（小写/大写/数字）固定。
# 对可替换字符逐个分配最终类型：dp[mask] 表示已覆盖类型集合 mask 的最小操作次数，
# 同类替换代价 0，异类替换代价 1；最终无法同时覆盖三类则输出 -1。
# 复杂度 O(n · |S| · 3 · 8)，规模很小。
import sys


def solve(s: str) -> int:
    has = [False, False, False]   # 0 小写 1 大写 2 数字：不可变字符已具备的类型
    pool = []                    # 可替换字符的原始类型
    for ch in s:
        if ch.islower():
            if ch == 'o':
                pool.append(0)
            else:
                has[0] = True
        elif ch.isupper():
            if ch == 'O':
                pool.append(1)
            else:
                has[1] = True
        elif ch.isdigit():
            if ch == '0':
                pool.append(2)
            else:
                has[2] = True

    INF = 10 ** 9
    dp = [INF] * 8
    start = 0
    for t in range(3):
        if has[t]:
            start |= 1 << t
    dp[start] = 0

    for orig in pool:
        ndp = dp[:]
        for mask in range(8):
            if dp[mask] == INF:
                continue
            for t in range(3):
                nm = mask | (1 << t)
                cost = 0 if t == orig else 1
                if dp[mask] + cost < ndp[nm]:
                    ndp[nm] = dp[mask] + cost
        dp = ndp

    return dp[7] if dp[7] != INF else -1


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    out = []
    for i in range(1, n + 1):
        out.append(str(solve(data[i].decode())))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
