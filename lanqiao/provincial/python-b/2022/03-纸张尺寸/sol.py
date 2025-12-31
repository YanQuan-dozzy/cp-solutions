# 蓝桥杯 2022 省赛 Python B 组 · C · 纸张尺寸
# 算法：从 A0 开始每次把长边折半（下取整），折 k 次后输出长边、短边；复杂度 O(k)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    k = int(data[0][1:])          # "A3" -> 3
    h, w = 1189, 841              # 长边、短边
    for _ in range(k):
        h //= 2                   # 沿长边对折，长边变短（下取整），两者交换
        if h < w:
            h, w = w, h
    print(h)
    print(w)


if __name__ == "__main__":
    main()
