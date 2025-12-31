# 蓝桥杯 2025 国赛 Python B 组 · B · 派对邀请方案
# 填空题：员工 x 的直属上司是 2x，若 x 受邀则 2x 不受邀。边 x—2x 构成一片森林，
# 问题等价于求森林的独立集个数（空集合法），对 1e9+7 取模。
# 树形 DP：dp0[u]=∏(dp0[v]+dp1[v])（u 不选），dp1[u]=∏dp0[v]（u 选），各棵树相乘。
# 最终答案：547847952。
import sys

MOD = 10 ** 9 + 7


def main() -> None:
    N = 2025
    adj = [[] for _ in range(N + 1)]
    for x in range(1, N + 1):
        if 2 * x <= N:
            adj[x].append(2 * x)
            adj[2 * x].append(x)

    sys.setrecursionlimit(1000000)
    seen = [False] * (N + 1)

    def dfs(u: int, p: int):
        seen[u] = True
        d0 = 1  # u 不邀请
        d1 = 1  # u 邀请
        for v in adj[u]:
            if v == p:
                continue
            c0, c1 = dfs(v, u)
            d0 = d0 * ((c0 + c1) % MOD) % MOD
            d1 = d1 * c0 % MOD
        return d0, d1

    ans = 1
    for u in range(1, N + 1):
        if not seen[u]:
            c0, c1 = dfs(u, 0)
            ans = ans * ((c0 + c1) % MOD) % MOD
    print(ans)


if __name__ == "__main__":
    main()
