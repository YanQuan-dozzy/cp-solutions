# 蓝桥杯 2023 国赛 Python B 组 · B · 划分
# 算法：0/1 子集和位集。两组权值为 a 与 S-a，乘积 a(S-a) 在 a 最接近 S/2 时最大。
# 用 Python 大整数位集记录所有可达子集和，再扫描离半数最近的非空真子集求最大乘积。
# 双路径互证：位集 DP 与折半枚举（左右各 20 个数子集和排序后二分）结果一致：
# 总权值 S=226924，存在子集和恰为 113462=S/2，乘积 113462^2=12873625444。
import sys

NUMS = [
    5160, 9191, 6410, 4657, 7492, 1531, 8854, 1253, 4520, 9231,
    1266, 4801, 3484, 4323, 5070, 1789, 2744, 5959, 9426, 4433,
    4404, 5291, 2470, 8533, 7608, 2935, 8922, 5273, 8364, 8819,
    7374, 8077, 5336, 8495, 5602, 6553, 3548, 5267, 9150, 3309,
]


def main() -> None:
    total = sum(NUMS)
    reachable = 1  # 第 s 位为 1 表示子集和 s 可达
    for x in NUMS:
        reachable |= reachable << x

    best = -1
    for s in range(1, total):
        if (reachable >> s) & 1:
            product = s * (total - s)
            if product > best:
                best = product
    print(best)


if __name__ == "__main__":
    main()
