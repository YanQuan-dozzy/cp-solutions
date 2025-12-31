# 蓝桥杯 2025 省赛 Python A 组 · F · 拼好数
# 算法：每个数只记 min(6, 6 的个数)，枚举 (2,2,2) 组数与 3 的搭配，剩余贪心配对大数；复杂度 O(n1·n2)
import sys


def hosts_after(n1, n2, n4, n5):
    """给定 1、2 与 4、5 的个数，最多能有多少个大数带上小数搭档。"""
    H = 0
    t = min(n5, n1); H += t; n5 -= t; n1 -= t        # 5 + 1
    t = min(n4, n2); H += t; n4 -= t; n2 -= t        # 4 + 2
    t = min(n5, n2); H += t; n5 -= t; n2 -= t        # 5 + 2
    big = n4 + n5
    t = min(n1 // 2, big); H += t; n1 -= 2 * t; big -= t        # 大数 + 1 + 1
    t = min(min(n1, n2), big); H += t; n1 -= t; n2 -= t; big -= t   # 大数 + 1 + 2
    t = min(n2 // 2, big); H += t                                 # 大数 + 2 + 2
    return H


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    cnt = [0] * 7
    for x in data[1:1 + n]:
        c = min(6, x.count(b"6"))
        cnt[c] += 1

    res = cnt[6]                      # 已含 6 个 6 的数各自成组
    n1, n2, n3, n4, n5 = cnt[1], cnt[2], cnt[3], cnt[4], cnt[5]
    B = n3 + n4 + n5                  # 大数：任意两个之和都 >= 6
    best = 0
    for c222 in range(n2 // 3 + 1):
        r2 = n2 - 3 * c222
        for x3 in range(min(n3, r2) + 1):
            po = min(x3, n1)          # 3 的搭档优先用 1
            pt = x3 - po
            if x3 + pt > r2:
                continue
            A = x3 + hosts_after(n1 - po, r2 - x3 - pt, n4, n5)
            cand = c222 + (B + A) // 2
            if cand > best:
                best = cand
    print(res + best)


if __name__ == "__main__":
    main()
