# 蓝桥杯 2026 国赛 Python A 组 · D · 糖分极限
# 算法：先做完全背包可达性 DP：reach[t] 表示只用 a、b 能否恰好凑出 t 克。
# g[t] 表示不使用开合跳时，不超过 t 克能达到的最大糖分。
# 枚举减半前的可达糖分 x，减半为 floor(x/2)，之后再用 g[N-floor(x/2)] 补到最大；
# 与“不减半”的 g[N] 取最大值。复杂度 O(N)，内存 O(N)。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    a = int(data[1])
    b = int(data[2])

    reach = bytearray(N + 1)
    reach[0] = 1
    for t in range(1, N + 1):
        if t >= a and reach[t - a]:
            reach[t] = 1
        elif t >= b and reach[t - b]:
            reach[t] = 1

    g = [0] * (N + 1)
    for t in range(1, N + 1):
        g[t] = g[t - 1]
        if reach[t]:
            g[t] = t

    best = g[N]  # 不使用开合跳
    for x in range(N + 1):
        if reach[x]:
            h = x // 2
            cand = h + g[N - h]
            if cand > best:
                best = cand
    print(best)


if __name__ == "__main__":
    main()
