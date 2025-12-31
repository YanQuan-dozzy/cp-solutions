# 蓝桥杯 2023 国赛 Python B 组 · I · 贸易航线
# 算法：单槽交易 DP × 容量 k。一条槽位同一时刻最多持有一件商品：e 为空仓时的现金，
# h[j] 为持有第 j 种商品时的现金。每到一地先按现价卖出（e=max(e,h[j]+P)），
# 再用现金买入（h[j]=max(h[j],e-P)）。各槽位相互独立：任一槽位收益不超过单槽最优，
# 把最优单槽策略复制 k 份即可装满 k 个槽位，故总收益 = k × 单槽最优收益。
# 复杂度 O(n·m)，空间 O(m)；n ≤ 1e5，m ≤ 10。
import sys

NEG = -10**30


def main() -> None:
    data = sys.stdin.buffer.read().split()
    p = 0
    n = int(data[p]); m = int(data[p + 1]); k = int(data[p + 2]); p += 3

    empty = 0
    hold = [NEG] * m

    for _ in range(n):
        row = [int(data[p + j]) for j in range(m)]
        p += m
        # 先卖出持有的商品，回笼现金
        for j in range(m):
            if row[j] != -1 and hold[j] > NEG:
                empty = max(empty, hold[j] + row[j])
        # 再用现金买入商品
        for j in range(m):
            if row[j] != -1:
                hold[j] = max(hold[j], empty - row[j])

    print(k * empty)


if __name__ == "__main__":
    main()
