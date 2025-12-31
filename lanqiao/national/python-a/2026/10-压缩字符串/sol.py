# 蓝桥杯 2026 国赛 Python A 组 · J · 压缩字符串
# 算法：'#' 不可删除且把字符串分成若干非 0/1 段；每段内部可以删到只剩一个字符，
# 最终串就是各段选出的子序列再用 '#' 连接。按 '#' 分界唯一，不同选择不会跨段重复计数。
# 对每段先求“长度为 l 的不同子序列个数” d[l]（经典去重子序列 DP），
# 再做背包卷积：glob[l] 表示前若干段凑出长度 l 的不同串数，逐段合并；卷积用 NTT 加速。
# 复杂度：子序列 DP O(N·K)，多项式乘法 O(R·K log K)，R 为段数，K<=2026。
import sys

MOD = 998244353
_ROOT = 3


def ntt(a, invert):
    n = len(a)
    j = 0
    for i in range(1, n):
        bit = n >> 1
        while j & bit:
            j ^= bit
            bit >>= 1
        j ^= bit
        if i < j:
            a[i], a[j] = a[j], a[i]
    length = 2
    while length <= n:
        wlen = pow(_ROOT, (MOD - 1) // length, MOD)
        if invert:
            wlen = pow(wlen, MOD - 2, MOD)
        half = length // 2
        for i in range(0, n, length):
            w = 1
            for j in range(half):
                u = a[i + j]
                v = a[i + j + half] * w % MOD
                a[i + j] = (u + v) % MOD
                a[i + j + half] = (u - v) % MOD
                w = w * wlen % MOD
        length <<= 1
    if invert:
        invn = pow(n, MOD - 2, MOD)
        for i in range(n):
            a[i] = a[i] * invn % MOD


def poly_mul(a, b, trunc):
    """截断到次数 trunc 的多项式乘法（模 998244353）。"""
    need = len(a) + len(b) - 1
    size = 1
    while size < need:
        size <<= 1
    fa = a + [0] * (size - len(a))
    fb = b + [0] * (size - len(b))
    ntt(fa, False)
    ntt(fb, False)
    for i in range(size):
        fa[i] = fa[i] * fb[i] % MOD
    ntt(fa, True)
    res = fa[:trunc + 1]
    res += [0] * (trunc + 1 - len(res))
    return res


def distinct_subseq(seg):
    """返回 dp[l]：该段长度为 l 的不同子序列个数（dp[0]=1 表示空串）。"""
    dp = [1]
    prev = {}
    for ch in seg:
        old = prev.get(ch)
        ndp = dp + [0]
        for l in range(1, len(dp) + 1):
            ndp[l] += dp[l - 1]
        if old is not None:
            for l in range(1, len(old) + 1):
                ndp[l] -= old[l - 1]
        prev[ch] = dp[:]
        dp = ndp
    return dp


def main():
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    K = int(data[1])
    S = data[2].decode() if isinstance(data[2], bytes) else data[2]

    segments = [seg for seg in S.split("#") if seg]
    hash_cnt = S.count("#")
    # 目标长度 K 含 '#' 本身，各段选出的子序列总长度为 K - hash_cnt
    target = K - hash_cnt
    if target < len(segments):
        print(0)
        return

    glob = [0] * (target + 1)
    glob[0] = 1
    for seg in segments:
        d = distinct_subseq(seg)
        d[0] = 0  # 每段至少保留 1 个字符，不计空串贡献
        glob = poly_mul(glob, d, target)

    print(glob[target] % MOD)


if __name__ == "__main__":
    main()
