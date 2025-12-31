# 蓝桥杯 2025 国赛 Python A 组 · A · 最大周长
# 算法：面积固定为 2025，枚举正整数因子对 a*b=2025，周长 2*(a+b) 取最大值；
# 复杂度 O(sqrt(2025))。结果填空题，空输入直接输出答案。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    area = 2025
    ans = 0
    for a in range(1, int(area ** 0.5) + 1):
        if area % a == 0:
            b = area // a
            ans = max(ans, 2 * (a + b))
    print(ans)


if __name__ == "__main__":
    main()
