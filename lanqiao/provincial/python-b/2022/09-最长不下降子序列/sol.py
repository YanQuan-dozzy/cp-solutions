# 蓝桥杯 2022 省赛 Python B 组 · I · 最长不下降子序列
# 算法：f=以 i 结尾的 LNDS、g=以 i 开头的 LNDS（树状数组按值前缀取 max），答案 = max{f[j]+K+g[k]}；复杂度 O(n log n)
import sys
from bisect import bisect_left


def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [int(x) for x in data[2:2 + n]]

    vals = sorted(set(a))
    m = len(vals)
    rk = [bisect_left(vals, x) + 1 for x in a]      # 离散化到 1..m

    def bit_upd(bit, i, v):
        while i <= m:
            if v > bit[i]:
                bit[i] = v
            i += i & -i

    def bit_qry(bit, i):
        r = 0
        while i > 0:
            if bit[i] > r:
                r = bit[i]
            i -= i & -i
        return r

    # f[i]：以 i 结尾的最长不下降子序列长度（1-indexed）
    f = [0] * (n + 2)
    bit = [0] * (m + 2)
    for i in range(1, n + 1):
        f[i] = bit_qry(bit, rk[i - 1]) + 1
        bit_upd(bit, rk[i - 1], f[i])

    # g[i]：以 i 开头的最长不下降子序列长度，值域反转后同样是"前缀取 max"
    g = [0] * (n + 2)
    bit = [0] * (m + 2)
    for i in range(n, 0, -1):
        rev = m + 1 - rk[i - 1]
        g[i] = bit_qry(bit, rev) + 1
        bit_upd(bit, rev, g[i])

    ans = k                                       # 整段都被改
    for i in range(1, n - k + 1):
        ans = max(ans, k + f[i])                  # 改动段贴右边界
    for i in range(k + 1, n + 1):
        ans = max(ans, k + g[i])                  # 改动段贴左边界

    bit = [0] * (m + 2)
    for col in range(1, n + 1):
        j = col - k - 1                           # 左段末元素允许的最大下标
        if j >= 1:
            bit_upd(bit, rk[j - 1], f[j])
        left = bit_qry(bit, rk[col - 1])          # 取 A[j] <= A[col] 的最优 f[j]
        if left > 0:
            ans = max(ans, left + k + g[col])
    print(ans)


if __name__ == "__main__":
    main()
