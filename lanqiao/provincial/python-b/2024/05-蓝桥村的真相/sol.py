# 蓝桥杯 2024 省赛 Python B 组 · E · 蓝桥村的真相
# 算法：真假序列由相邻两项唯一确定，只有全假与周期 3 的两类解，答案 n%3==0 ? 2n : n；复杂度 O(T)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    for i in range(t):
        n = int(data[1 + i])
        out.append(str(2 * n if n % 3 == 0 else n))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
