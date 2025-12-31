# 蓝桥杯 2026 省赛 Python C 组 · B · 调皮的橘猫
# 算法：按十进制位数分段统计 1..X 的贴纸总数 f(X)，答案为 f(R) − f(2026)；复杂度 O(log X)
def stickers(x: int) -> int:
    """编号 1..x 一共贴了多少张单字符贴纸。"""
    total = 0
    low = 1                     # 当前位数段的最小值 10^(len-1)
    length = 1
    while low <= x:
        high = min(x, low * 10 - 1)
        total += (high - low + 1) * length
        low *= 10
        length += 1
    return total


def main() -> None:
    R = 2026041221046202        # 最后一个完好的盲盒编号
    BAD = 2026                  # 被咬坏的前 2026 个
    print(stickers(R) - stickers(BAD))


if __name__ == "__main__":
    main()
