# 数恰好 N 个内部结点的红黑树个数 mod 1e9+7 — 同 solution.cpp 的 Python 版
import sys

def solve(n: int) -> int:
    MOD = 10**9 + 7
    f = [0] * (n + 1)
    f[0] = 1            # NULL 空子树
    if n >= 1:
        f[1] = 1        # 单个红结点
    ans = 0
    while True:
        A = [0] * (n + 1)   # 黑根子树计数
        for m in range(1, n + 1):
            A[m] = sum(f[i] * f[m - 1 - i] for i in range(m)) % MOD
        if not any(A[1:]):
            break
        ans = (ans + A[n]) % MOD
        nf = [0] * (n + 1)  # f = A + (A 卷 A)
        for m in range(1, n + 1):
            nf[m] = (A[m] + sum(A[i] * A[m - 1 - i] for i in range(1, m))) % MOD
        f = nf
    return ans

if __name__ == "__main__":
    n = int(sys.stdin.read().split()[0])
    print(solve(n))
