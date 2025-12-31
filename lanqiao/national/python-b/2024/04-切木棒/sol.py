# 蓝桥杯 2024 国赛 Python B 组 · D · 切木棒
# 算法：二分最终最长段长度 T。一根长度 L 的木棒切成每段 ≤T 需要 ceil(L/T)-1 = (L-1)//T 刀；
# 总刀数随 T 单调不增，故可二分最小可行 T。复杂度 O(n log max L)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    sticks = [int(x) for x in data[2:2 + n]]

    def cuts_needed(t: int) -> int:
        return sum((x - 1) // t for x in sticks)

    lo, hi = 1, max(sticks)
    while lo < hi:
        mid = (lo + hi) // 2
        if cuts_needed(mid) <= m:
            hi = mid
        else:
            lo = mid + 1
    print(lo)


if __name__ == "__main__":
    main()
