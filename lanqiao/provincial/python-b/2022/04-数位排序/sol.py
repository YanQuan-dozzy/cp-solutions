# 蓝桥杯 2022 省赛 Python B 组 · D · 数位排序
# 算法：按数位和分桶（桶内按数值天然有序），两遍扫描定出第 m 个；复杂度 O(n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])

    # 第一遍：统计每个数位和有多少个数（数位和最大为 9*6=54）
    cnt = [0] * 60
    for x in range(1, n + 1):
        s, y = 0, x
        while y:
            s += y % 10
            y //= 10
        cnt[s] += 1

    # 定位第 m 个元素落在哪个数位和
    left = m
    target = 0
    for s in range(1, 60):
        if left > cnt[s]:
            left -= cnt[s]
        else:
            target = s
            break

    # 第二遍：在数位和等于 target 的数中（数值升序）取第 left 个
    for x in range(1, n + 1):
        s, y = 0, x
        while y:
            s += y % 10
            y //= 10
        if s == target:
            left -= 1
            if left == 0:
                print(x)
                return


if __name__ == "__main__":
    main()
