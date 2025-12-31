# 蓝桥杯 2023 国赛 Python B 组 · J · 困局
# 算法：组合计数 + 小规模打表。每道传送门最多被触发一次，“至少传送 2k 次” 等价于
# 2k 个端点组成的完美匹配中每道门都被走到。先在压缩情形 n=2k 下 DFS 枚举所有
# 配对方案、模拟小偷行走过程，统计合法匹配数 cnt[k]；再从 n 个坐标中选出 2k 个
# 端点，方案数为 C(n,2k)·cnt[k]，对 998244353 取模。
# k < min(n,8)，打表规模 ≤ 7；组合数 O(k) 求逆元。
import sys

MOD = 998244353


def count_valid_matchings(k: int) -> int:
    """n=2k 压缩情形下，合法（每道门都被触发）的完美匹配数。"""
    t = 2 * k
    link = [0] * (t + 1)
    answer = 0

    def simulate() -> bool:
        visited = [False] * (t + 1)
        x = 0
        teleports = 0
        while True:
            x += 1
            if x > t:
                break
            if link[x] and not visited[x]:
                visited[x] = True
                x = link[x]
                teleports += 1
        return teleports >= 2 * k

    def dfs(u: int) -> None:
        nonlocal answer
        while u <= t and link[u]:
            u += 1
        if u > t:
            if simulate():
                answer += 1
            return
        for v in range(u + 1, t + 1):
            if not link[v]:
                link[u] = v
                link[v] = u
                dfs(u + 1)
                link[u] = link[v] = 0

    dfs(1)
    return answer


# 预打表 k=1..7
TABLE = [0] * 8
for _k in range(1, 8):
    TABLE[_k] = count_valid_matchings(_k)


def comb(n: int, m: int) -> int:
    if m < 0 or m > n:
        return 0
    m = min(m, n - m)
    numerator = 1
    denominator = 1
    for i in range(1, m + 1):
        numerator = numerator * (n - i + 1) % MOD
        denominator = denominator * i % MOD
    return numerator * pow(denominator, MOD - 2, MOD) % MOD


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    k = int(data[1])
    if 2 * k > n:
        print(0)
        return
    print(comb(n, 2 * k) * TABLE[k] % MOD)


if __name__ == "__main__":
    main()
