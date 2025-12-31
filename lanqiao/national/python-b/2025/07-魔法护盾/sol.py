# 蓝桥杯 2025 国赛 Python B 组 · G · 魔法护盾
# 状态 DP：dp[x] 表示处理到当前房间、护盾值为 x 时所用的最少增幅房间数。
# 每个房间两种选择：不增幅 shield=min(c, x+s_i)；增幅 shield=min(c, x+2*s_i)，代价 +1。
# 先过滤护盾低于攻击的状态，再做 Pareto 剪枝：护盾更高且代价不更高的状态支配其余状态。
# 复杂度随可达护盾状态数增长，n ≤ 10000。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    c = int(data[1])
    b = int(data[2])
    s = list(map(int, data[3:3 + n]))
    a = list(map(int, data[3 + n:3 + 2 * n]))

    dp = {b: 0}
    for i in range(n):
        ndp = {}
        si = s[i]
        for x, cost in dp.items():
            y = min(c, x + si)
            if y >= 0:
                old = ndp.get(y)
                if old is None or cost < old:
                    ndp[y] = cost
            y2 = min(c, x + 2 * si)
            if y2 >= 0:
                c2 = cost + 1
                old = ndp.get(y2)
                if old is None or c2 < old:
                    ndp[y2] = c2
        # 护盾低于本房间攻击的状态不可能存活
        ndp = {y: co for y, co in ndp.items() if y >= a[i]}
        # Pareto 前沿：按护盾升序，从高到低保留代价严格递减的状态
        items = sorted(ndp.items())
        kept = {}
        min_cost = 10 ** 9
        for y, co in reversed(items):
            if co < min_cost:
                kept[y] = co
                min_cost = co
        dp = kept
        if not dp:
            print(-1)
            return

    print(min(dp.values()))


if __name__ == "__main__":
    main()
