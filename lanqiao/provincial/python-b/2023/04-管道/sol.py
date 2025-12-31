# 蓝桥杯 2023 省赛 Python B 组 · D · 管道
# 二分答案 T：第 i 个阀门在 T >= S_i 时覆盖 [L_i-(T-S_i), L_i+(T-S_i)]，
# 判断这些区间能否覆盖 [1, len]。L_i 已递增，合并区间 O(n)。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); length = int(data[1])
    L = [0] * n
    S = [0] * n
    p = 2
    for i in range(n):
        L[i] = int(data[p]); S[i] = int(data[p + 1]); p += 2

    def ok(T):
        reach = 0                     # 已覆盖到 [1, reach]
        for i in range(n):
            if T < S[i]:
                continue
            d = T - S[i]
            lo = max(1, L[i] - d)
            hi = min(length, L[i] + d)
            if lo > reach + 1:
                if L[i] - d > reach + 1:
                    continue
            if lo <= reach + 1:
                reach = max(reach, hi)
                if reach >= length:
                    return True
        return reach >= length

    lo, hi = min(S), min(S) + length + 10 ** 9
    while lo < hi:
        mid = (lo + hi) // 2
        if ok(mid):
            hi = mid
        else:
            lo = mid + 1
    print(lo)


if __name__ == "__main__":
    main()
