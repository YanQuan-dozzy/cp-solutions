# 蓝桥杯 2025 省赛 Python A 组 · A · 偏蓝
# 算法：固定蓝分量 b，红绿各可取 0..b-1 共 b 种，答案 = Σ b²；复杂度 O(1)
import sys


def main():
    ans = 0
    for b in range(256):
        ans += b * b
    print(ans)   # 5559680


if __name__ == "__main__":
    main()
