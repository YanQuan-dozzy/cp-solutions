# 蓝桥杯 2026 省赛 Python B 组 · H · 位数求和
# 算法：单调栈求出每个数作为最大值的区间范围，再按「区间长度落在哪个十进制位段」用前缀计数公式一次算出权重；复杂度 O(n log n)
import sys

MOD = 998244353


def cnt_leq(L: int, R: int, t: int) -> int:
    """满足 1<=x<=L, 1<=y<=R, x+y<=t 的 (x,y) 对数"""
    if t <= 0:
        return 0
    xm = min(L, t - 1)
    if xm <= 0:
        return 0
    k1 = min(xm, max(0, t - R))          # 这一段 min(R, t-x) 取到 R
    res = k1 * R
    m = xm - k1
    if m > 0:                            # 剩下的一段 min(R, t-x) = t-x
        res += m * t - (k1 + 1 + xm) * m // 2
    return res


def weight(L: int, R: int) -> int:
    """sum_{x=1..L} sum_{y=1..R} f(x+y-1)，f 为十进制位数"""
    maxlen = L + R - 1
    total = 0
    lo = 1
    d = 1
    while lo <= maxlen:
        hi = min(maxlen, 10 ** d - 1)
        # 长度落在 [lo, hi] 的区间数量 = cnt(hi+1) - cnt(lo)
        total += d * (cnt_leq(L, R, hi + 1) - cnt_leq(L, R, lo))
        lo = hi + 1
        d += 1
    return total


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    left = [0] * n      # 左侧可选长度（含自身），取自上一个「严格大于」的位置
    right = [0] * n     # 右侧可选长度（含自身），取到下一个「大于等于」的位置
    st = []
    for i in range(n):
        while st and a[st[-1]] <= a[i]:
            st.pop()
        left[i] = i - (st[-1] if st else -1)
        st.append(i)
    st.clear()
    for i in range(n - 1, -1, -1):
        while st and a[st[-1]] < a[i]:
            st.pop()
        right[i] = (st[-1] if st else n) - i
        st.append(i)

    ans = 0
    for i in range(n):
        ans += a[i] % MOD * (weight(left[i], right[i]) % MOD)
        ans %= MOD
    sys.stdout.write(str(ans % MOD) + "\n")


if __name__ == "__main__":
    main()
