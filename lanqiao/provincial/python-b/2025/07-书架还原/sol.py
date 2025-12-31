# 蓝桥杯 2025 省赛 Python B 组 · G · 书架还原
# 算法：最少交换次数 = n - 置换的环个数；复杂度 O(n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [0] + [int(x) for x in data[1:1 + n]]

    seen = bytearray(n + 1)
    cycles = 0
    for i in range(1, n + 1):
        if not seen[i]:
            cycles += 1
            j = i
            while not seen[j]:
                seen[j] = 1
                j = a[j]
    print(n - cycles)


if __name__ == "__main__":
    main()
