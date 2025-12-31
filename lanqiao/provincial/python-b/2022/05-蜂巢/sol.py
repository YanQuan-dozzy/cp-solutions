# 蓝桥杯 2022 省赛 Python B 组 · E · 蜂巢
# 算法：把 (d,p,q) 换成斜坐标 (i,j)，两点距离 = max(|di|,|dj|,|di+dj|)；复杂度 O(1)
import sys

# 六个方向在"缩放两倍"的直角坐标里的向量：0 正西、1 西偏北、2 东偏北、3 正东、4 东偏南、5 西偏南
VX = (-2, -1, 1, 2, 1, -1)
VY = (0, 1, 1, 0, -1, -1)


def coord(d, p, q):
    """先走 p 步方向 d，再走 q 步方向 (d+2)%6，返回斜坐标 (i, j)。"""
    x = p * VX[d] + q * VX[(d + 2) % 6]
    y = p * VY[d] + q * VY[(d + 2) % 6]
    return (x - y) // 2, y          # 基向量取 (2,0) 与 (1,1)，反解出 i、j


def main():
    d1, p1, q1, d2, p2, q2 = map(int, sys.stdin.buffer.read().split())
    i1, j1 = coord(d1, p1, q1)
    i2, j2 = coord(d2, p2, q2)
    di, dj = i2 - i1, j2 - j1
    print(max(abs(di), abs(dj), abs(di + dj)))


if __name__ == "__main__":
    main()
