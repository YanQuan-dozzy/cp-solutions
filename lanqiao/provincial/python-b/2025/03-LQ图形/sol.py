# 蓝桥杯 2025 省赛 Python B 组 · C · LQ图形
# 算法：先输出 h 行、每行 w 个 Q；再输出 w 行、每行 w+v 个 Q；复杂度 O((h+w)*(w+v))
import sys


def main():
    data = sys.stdin.buffer.read().split()
    w, h, v = int(data[0]), int(data[1]), int(data[2])
    out = []
    bar = "Q" * w
    bottom = "Q" * (w + v)
    for _ in range(h):
        out.append(bar)
    for _ in range(w):
        out.append(bottom)
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
