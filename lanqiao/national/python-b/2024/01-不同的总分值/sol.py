# 蓝桥杯 2024 国赛 Python B 组 · A · 不同的总分值
# 算法：每档分数 5/10/15/20/25 各出现两道，每档可取 0、1、2 道；bitset 求所有子集和并去重计数。
# 独立互证：分组枚举每档选择数 {0,1,2} 求不同和集合，两条路径结果一致，答案 31。
import sys


def main() -> None:
    scores = [5, 5, 10, 10, 15, 15, 20, 20, 25, 25]
    dp = {0}
    for s in scores:
        dp |= {x + s for x in dp}
    print(len(dp))


if __name__ == "__main__":
    main()
