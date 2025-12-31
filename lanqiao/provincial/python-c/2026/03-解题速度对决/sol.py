# 蓝桥杯 2026 省赛 Python C 组 · C · 解题速度对决
# 算法：总用时 = n·t + d·(1+2+…+(n−1)) = n·t + d·n(n−1)/2（最后一题后不必休息），比大小；复杂度 O(1)/组
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    pos = 1
    for _ in range(t):
        n, t1, d1, t2, d2 = (int(x) for x in data[pos:pos + 5])
        pos += 5
        rest = n * (n - 1) // 2          # 休息次数权重 1+2+…+(n-1)
        blue = n * t1 + d1 * rest
        red = n * t2 + d2 * rest
        out.append("BLUE" if blue < red else ("RED" if blue > red else "DRAW"))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
