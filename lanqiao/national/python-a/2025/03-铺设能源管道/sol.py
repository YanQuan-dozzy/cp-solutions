# 蓝桥杯 2025 国赛 Python A 组 · C · 铺设能源管道
# 算法：在 N 本身、“逐位进位、后缀补 0”的候选，以及下一个 10 的幂中，选数位和最小、
# 并列时数值最小者；候选数 O(len(N)) 个，复杂度 O(log N)，N ≤ 10^9 可过。
import sys


def digit_sum(x: int) -> int:
    return sum(map(int, str(x)))


def main() -> None:
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    s = str(N)
    best, best_sum = N, digit_sum(N)
    L = len(s)
    # 下一个 10 的幂（数位和为 1，是理论下界）
    for cand in (10 ** L,):
        sm = digit_sum(cand)
        if sm < best_sum or (sm == best_sum and cand < best):
            best, best_sum = cand, sm
    # 枚举在前 i+1 位上进位一位、其余位补 0 的候选
    for i in range(L):
        prefix = int(s[:i + 1]) + 1
        cand = int(str(prefix) + '0' * (L - i - 1))
        sm = digit_sum(cand)
        if sm < best_sum or (sm == best_sum and cand < best):
            best, best_sum = cand, sm
    print(best)


if __name__ == "__main__":
    main()
