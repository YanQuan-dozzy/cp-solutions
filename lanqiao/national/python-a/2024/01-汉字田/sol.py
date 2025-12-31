# 蓝桥杯 2024 国赛 Python A 组 · A · 汉字田
# 算法：把 9 个点放在 3x3 网格上，枚举所有点对，用归一化的直线方程
# ax+by+c=0 去重；一条直线上挂到的点对数等于该直线经过的点数 C(k,2)，
# 点对数为 2 即恰好经过 2 个点。复杂度 O(9^3)，常数级别。
import sys
from math import gcd


def main() -> None:
    pts = [(x, y) for y in range(3) for x in range(3)]
    lines = {}
    for i in range(len(pts)):
        x1, y1 = pts[i]
        for j in range(i + 1, len(pts)):
            x2, y2 = pts[j]
            a = y2 - y1
            b = x1 - x2
            c = x2 * y1 - x1 * y2
            g = gcd(gcd(abs(a), abs(b)), abs(c))
            a, b, c = a // g, b // g, c // g
            if a < 0 or (a == 0 and b < 0):
                a, b, c = -a, -b, -c
            lines.setdefault((a, b, c), 0)
            lines[(a, b, c)] += 1
    # 三点共线的直线会贡献 C(3,2)=3 个点对；其余直线只贡献 1 个点对（恰过两点）
    ans = sum(1 for cnt in lines.values() if cnt == 1)
    print(ans)


if __name__ == "__main__":
    main()
