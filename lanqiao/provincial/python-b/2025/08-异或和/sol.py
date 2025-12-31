# 蓝桥杯 2025 省赛 Python B 组 · H · 异或和
# 算法：按二进制位拆贡献，对每一位统计「前面与该位不同的位置的下标和」；复杂度 O(21n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    ans = 0
    for b in range(21):
        mask = 1 << b
        cnt0 = cnt1 = 0          # 前面该位为 0/1 的个数
        sum0 = sum1 = 0          # 前面该位为 0/1 的下标之和（1 起）
        for j in range(1, n + 1):
            if a[j - 1] & mask:
                ans += mask * (j * cnt0 - sum0)
                cnt1 += 1
                sum1 += j
            else:
                ans += mask * (j * cnt1 - sum1)
                cnt0 += 1
                sum0 += j
    print(ans)


if __name__ == "__main__":
    main()
