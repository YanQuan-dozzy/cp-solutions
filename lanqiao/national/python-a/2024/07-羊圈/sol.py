# 蓝桥杯 2024 国赛 Python A 组 · G · 羊圈
# 状压 DP：f(x, c) 表示从第 x 头羊开始、剩余各长度羊圈数量为 c 时，能框住的逃跑概率
# 期望最大值。放过第 x 头羊 f(x+1, c)；或选一种长度羊圈从 x 框住连续一段，奖励这段概率
# 前缀和，跳到 x+L 并把该长度数量减一。答案 = 总概率 - f(1, 初始数量)。
# 相同长度羊圈等价：按长度分组，状态用混合进制整数编码各组剩余数量；奖励表与每个状态的
# 可用组、转移后状态均预计算，转移按位置倒序迭代滚动。复杂度 O(m · 状态数 · 组数)，
# n ≤ 15、m ≤ 200。
import sys
from collections import Counter
from array import array


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    raw = list(map(int, data[2:2 + n]))
    probs = list(map(float, data[2 + n:2 + n + m]))

    pref = [0.0] * (m + 1)
    for i, p in enumerate(probs):
        pref[i + 1] = pref[i] + p

    # 按长度分组：组内羊圈等价，状态只记各组剩余数量
    cnt = Counter(raw)
    groups = sorted(cnt.keys())
    d = len(groups)
    counts = [cnt[L] for L in groups]
    radix = [c + 1 for c in counts]
    stride = [1] * d
    for g in range(1, d):
        stride[g] = stride[g - 1] * radix[g - 1]
    n_states = stride[-1] * radix[-1] if d else 1
    full = n_states - 1

    # 预计算每个状态可用的组，以及选该组后的转移状态
    avail = [[] for _ in range(n_states)]
    nxt_st = [[0] * d for _ in range(n_states)]
    for s in range(n_states):
        for g in range(d):
            if (s // stride[g]) % radix[g] > 0:
                avail[s].append(g)
                nxt_st[s][g] = s - stride[g]

    # 奖励表 reward[g][x]：第 g 组长度从第 x 头羊开始框住的概率和；nx_tab 为跳转位置
    reward = [[0.0] * (m + 2) for _ in range(d)]
    nx_tab = [[0] * (m + 2) for _ in range(d)]
    for g, L in enumerate(groups):
        for x in range(1, m + 1):
            nx = min(m + 1, x + L)
            nx_tab[g][x] = nx
            reward[g][x] = pref[nx - 1] - pref[x - 1]

    # dp[x][s]：从第 x 头羊开始、状态 s 下能框住的最大概率和
    dp = [array('d', [0.0]) * n_states for _ in range(m + 2)]
    for x in range(m, 0, -1):
        cur = dp[x]
        nxt = dp[x + 1]
        for s in range(n_states):
            best = nxt[s]
            for g in avail[s]:
                nx = nx_tab[g][x]
                cand = reward[g][x] + dp[nx][nxt_st[s][g]]
                if cand > best:
                    best = cand
            cur[s] = best

    kept = dp[1][full]
    print("{:.2f}".format(pref[m] - kept))


if __name__ == "__main__":
    main()
