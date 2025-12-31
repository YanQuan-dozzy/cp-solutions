# 蓝桥杯 2022 省赛 Python B 组 · H · 技能升级
# 算法：二分出第 M 大的升级收益阈值 t，取走所有 > t 的收益再补足 t；复杂度 O(N log maxA)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    a = [0] * n
    b = [0] * n
    p = 2
    max_a = 0
    for i in range(n):
        a[i] = int(data[p])
        b[i] = int(data[p + 1])
        p += 2
        if a[i] > max_a:
            max_a = a[i]

    def count_ge(t):
        """收益 >= t 的升级次数"""
        c = 0
        for i in range(n):
            if a[i] >= t:
                c += (a[i] - t) // b[i] + 1
                if c >= m:
                    return c          # 只需要和 m 比较，提前结束
        return c

    lo, hi, best = 1, max_a, 0
    while lo <= hi:
        mid = (lo + hi) // 2
        if count_ge(mid) >= m:
            best = mid
            lo = mid + 1
        else:
            hi = mid - 1

    if best == 0:
        # 所有技能能提供的收益次数都不足 M 次
        total = 0
        for i in range(n):
            k = (a[i] - 1) // b[i] + 1            # 正收益次数
            total += k * (2 * a[i] - (k - 1) * b[i]) // 2
        print(total)
        return

    total = used = 0
    for i in range(n):
        if a[i] > best:
            k = (a[i] - (best + 1)) // b[i] + 1   # 收益 > best 的次数
            total += k * (2 * a[i] - (k - 1) * b[i]) // 2
            used += k
    total += (m - used) * best
    print(total)


if __name__ == "__main__":
    main()
