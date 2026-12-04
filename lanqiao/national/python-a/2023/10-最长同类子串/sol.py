# 蓝桥杯 2023 国赛 Python A 组 · J · 最长同类子串
# 同类（参数化匹配）：A_i=A_j <=> B_i=B_j。求 S、T 各取一子串同为类的最大长度。
# 做法：把每个位置编码为「到同字符上一次出现的距离」，若上一次出现在当前窗口之外则记 0。
#   该编码对窗口内容是一一对应的，故「是否存在长度 k 的同类公共子串」= 两串长度 k 的窗口编码集合相交。
#   编码随窗口右移只需改动「上一个出现位置刚好被移出」的那些位置，摊还 O(1)，用滚动哈希维护。
#   对 k 二分（答案关于 k 单调）。
# 复杂度：O((|S|+|T|) log min(|S|,|T|))。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    s = data[0]
    t = data[1]
    n, m = len(s), len(t)

    def encode(x: bytes):
        """返回 (q, nxt)：q[i] 为到上一次同字符出现的距离（-1 表示没有），nxt[i] 为下一次出现位置。"""
        size = len(x)
        last = [-1] * 256
        q = [0] * size
        nxt = [-1] * size
        for i, ch in enumerate(x):
            p = last[ch]
            if p >= 0:
                q[i] = i - p
                nxt[p] = i
            last[ch] = i
        return q, nxt

    qs, nxs = encode(s)
    qt, nxt_ = encode(t)

    MASK = (1 << 64) - 1
    B = 1000003
    mod = 1 << 64
    pw = [1] * (max(n, m) + 1)
    for i in range(1, len(pw)):
        pw[i] = (pw[i - 1] * B) & MASK

    def has(k: int) -> bool:
        hs = set()
        add = hs.add
        h = 0
        k1 = k - 1
        i = 0
        while i < n:
            d = qs[i]
            if d >= k:
                d = 0
            h = (h * B + d) & MASK
            if i >= k1:
                add(h)
                j = i - k1
                nx = nxs[j]
                if nx >= 0 and nx <= i:
                    h = h - (nx - j) * pw[i - nx]
                    h &= MASK
            i += 1
        h = 0
        i = 0
        while i < m:
            d = qt[i]
            if d >= k:
                d = 0
            h = (h * B + d) & MASK
            if i >= k1:
                if h in hs:
                    return True
                j = i - k1
                nx = nxt_[j]
                if nx >= 0 and nx <= i:
                    h = h - (nx - j) * pw[i - nx]
                    h &= MASK
            i += 1
        return False

    lo, hi = 1, min(n, m)
    ans = 0
    while lo <= hi:
        mid = (lo + hi) >> 1
        if has(mid):
            ans = mid
            lo = mid + 1
        else:
            hi = mid - 1
    print(ans if ans else -1)


if __name__ == "__main__":
    main()
