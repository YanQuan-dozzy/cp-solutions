# 蓝桥杯 2024 省赛 Python A 组 · C · 数字诗意
# 与 2024 省赛 C/C++ C 组 C 题同题：不能表示成至少两个连续正整数之和的数恰是 2 的幂。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    bad = 0
    for i in range(1, n + 1):
        x = int(data[i])
        if x & (x - 1) == 0:      # 含 1
            bad += 1
    print(bad)


if __name__ == "__main__":
    main()
