# 蓝桥杯 2023 国赛 Python B 组 · A · 弹珠堆放
# 算法：三角锥数（四面体数）累加。高度 h 的金字塔所需弹珠为
#   T_h = 1 + 3 + 6 + ... + h(h+1)/2 = h(h+1)(h+2)/6，
# 题面给出 T_1=1, T_2=4, T_3=10, T_4=20，与该序列一致。
# 求最大 h 使 T_h ≤ 20230610。逐项累加与闭式公式两条路径互证：
# T_494=20214480 ≤ 20230610，T_495=20337240 > 20230610，答案 494。
import sys


def main() -> None:
    marbles = 20230610
    h = 0
    triangular = 0   # 第 h 层三角形数 1+2+...+h
    total = 0        # 累计弹珠 T_h
    while True:
        h += 1
        triangular += h
        total += triangular
        if total > marbles:
            h -= 1
            break
    print(h)


if __name__ == "__main__":
    main()
