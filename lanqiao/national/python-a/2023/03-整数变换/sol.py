# 蓝桥杯 2023 国赛 Python A 组 · C · 整数变换
# 题意：每分钟 n <- n - digit_sum(n)，求到 0 需要几分钟。
# 纯模拟对 n=1e9 要 ~2.5e7 次循环，CPython 判题超时，因此用「低 4 位分块跳跃」：
#   把 n 写成 H*M + L（M = 10^4，L ∈ [0, M)）。未从 L 借位时前缀不变，
#   digit_sum(n) = s(H) + s(L)，于是 L 的转移只依赖 p = s(H)：
#       L <- L - p - s(L)，为负则向 H 借 1（H -= 1, L += M）。
#   对用到的每个 p 惰性预计算「跳出当前块的步数 cost[L]」与跳出时的 L（endv[L]）；
#   p = 0（H 已为 0）时用 f[L] = 低 4 位一路减到 0 的步数。
# 复杂度：预处理 O(#p · M · 位数)，主循环 O(n / M)。
import sys

M = 10 ** 4


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])

    def ds(x: int) -> int:
        s = 0
        while x:
            s += x % 10
            x //= 10
        return s

    # 低 4 位单独归零的步数
    f = [0] * M
    for L in range(1, M):
        f[L] = 1 + f[L - ds(L)]

    cache = {}                     # p -> (cost, endv)

    def table(p: int):
        got = cache.get(p)
        if got is not None:
            return got
        cost = [0] * M
        endv = [0] * M
        for L in range(M):
            nxt = L - p - ds(L)
            if nxt < 0:
                cost[L] = 1
                endv[L] = nxt + M
            else:
                cost[L] = 1 + cost[nxt]
                endv[L] = endv[nxt]
        cache[p] = (cost, endv)
        return cache[p]

    H, L = divmod(n, M)
    ans = 0
    while H > 0:
        cost, endv = table(ds(H))
        ans += cost[L]
        L = endv[L]
        H -= 1
    ans += f[L]
    sys.stdout.write(str(ans) + "\n")


if __name__ == "__main__":
    main()
