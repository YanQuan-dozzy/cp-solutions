# 蓝桥杯 2025 省赛 Python A 组 · C · 2025图形
# 算法：第 i 行整体左移一位，故第 i 行第 j 列是 "2025"[(i + j) % 4]；复杂度 O(hw)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    h, w = int(data[0]), int(data[1])
    pat = "2025"
    out = []
    for i in range(h):
        out.append("".join(pat[(i + j) % 4] for j in range(w)))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
